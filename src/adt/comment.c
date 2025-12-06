#include <stdio.h>
#include <stdlib.h>
#include "comment.h"
#include "user.h"

AddressComment CreateComment(int id, Word author, Word content, Word timestamp)
{
    AddressComment P = (AddressComment)malloc(sizeof(CommentNode));
    if (P != NULL)
    {
        P->id = id;
        P->author = author;
        P->content = content;
        P->timestamp = timestamp;
        P->upvotes = 0;
        P->downvotes = 0;
        P->firstChild = NULL;
        P->nextSibling = NULL;
    }
    return P;
}

void DeallocateNode(AddressComment P)
{
    if (P == NULL)
        return;

    AddressComment child = P->firstChild;
    while (child != NULL)
    {
        AddressComment nextChild = child->nextSibling;
        DeallocateNode(child);
        child = nextChild;
    }

    free(P);
}

AddressComment SearchComment(CommentTree root, int id)
{
    if (root == NULL)
    {
        return NULL;
    }

    if (root->id == id)
    {
        return root;
    }

    // Cari di child
    AddressComment found = SearchComment(root->firstChild, id);
    if (found != NULL)
        return found;

    // Cari di sibling
    return SearchComment(root->nextSibling, id);
}

void InsertComment(CommentTree *root, int parentId, AddressComment newComment)
{
    if (newComment == NULL)
        return;

    // KASUS 1: Insert sebagai Root Level (Komentar Utama)
    if (parentId == ROOT_ID)
    {
        if (*root == NULL)
        {
            *root = newComment;
        }
        else
        {
            AddressComment temp = *root;
            while (temp->nextSibling != NULL)
            {
                temp = temp->nextSibling;
            }
            temp->nextSibling = newComment;
        }
    }

    // KASUS 2: Insert sebagai Reply (Child)
    else
    {
        AddressComment parent = SearchComment(*root, parentId);

        if (parent != NULL)
        {
            // Jika parent belum punya anak, ini jadi anak pertama
            if (parent->firstChild == NULL)
            {
                parent->firstChild = newComment;
            }
            else
            {
                // Jika sudah punya anak, masukkan di akhir list anak (sibling dari firstChild)
                AddressComment temp = parent->firstChild;
                while (temp->nextSibling != NULL)
                {
                    temp = temp->nextSibling;
                }
                temp->nextSibling = newComment;
            }
        }
        else
        {
            printf("Gagal: Parent Comment ID %d tidak ditemukan.\n", parentId);
        }
    }
}

void DeleteComment(CommentTree *root, int id)
{

    if (*root == NULL)
        return;

    if ((*root)->id == id)
    {
        AddressComment temp = *root;
        *root = (*root)->nextSibling;
        temp->nextSibling = NULL;
        DeallocateNode(temp);
        return;
    }

    // Jika bukan target, cari di child (cabang baru)
    DeleteComment(&((*root)->firstChild), id);
    DeleteComment(&((*root)->nextSibling), id);
}

void addUpvoteComment(AddressComment C)
{
    if (C != NULL)
    {
        C->upvotes++;
    }
}

void removeUpvoteComment(AddressComment C)
{
    if (C != NULL)
    {
        C->upvotes--;
    }
}

void addDownvoteComment(AddressComment C)
{
    if (C != NULL)
    {
        C->downvotes++;
    }
}

void removeDownvoteComment(AddressComment C)
{
    if (C != NULL)
    {
        C->downvotes--;
    }
}

int GetCommentKarma(AddressComment C)
{
    if (C == NULL)
        return 0;
    return C->upvotes - C->downvotes;
}

void PrintCommentTree(CommentTree root, int depth, ListUser *L)
{
    if (root == NULL)
        return;

    // 1. Dapatkan Author ID (Word) sebagai String
    char authorID_str[10];
    WordToString(root->author, authorID_str);

    // 2. Dapatkan objek User
    User foundUser = getUserByID(authorID_str);

    // 3. Tentukan nama yang akan ditampilkan
    char username[MAX_USERNAME_LENGTH];
    copyString(username, foundUser.username);

    if (depth > 0)
    {
        for (int i = 0; i < depth - 1; i++)
        {
            printf("    ");
        }
        printf("└── ");
    }

    printf("[%d] (%s) ", root->id, username);
    PrintWord(root->content);
    printf("\n");

    for (int i = 0; i < depth; i++)
    {
        printf("    ");
    }
    printf("     ↑ %d ↓ %d\n", root->upvotes, root->downvotes);

    // Lakukan Traversal Rekursif
    PrintCommentTree(root->firstChild, depth + 1, L);
    PrintCommentTree(root->nextSibling, depth, L);
}

int CountTotalComments(CommentTree root)
{
    if (root == NULL)
        return 0;
    return 1 + CountTotalComments(root->firstChild) + CountTotalComments(root->nextSibling);
}