#ifndef COMMENT_H
#define COMMENT_H

#include "boolean.h"
#include "mesinkata.h"
#include "user.h"

/* Definisi Konstanta */
#define ROOT_ID -1

/* Definisi Struktur Komentar */
typedef struct tCommentNode *AddressComment;
typedef struct tCommentNode
{
    int id;                     // ID Komentar (Integer)
    Word author;                // Penulis Komentar
    Word content;               // Isi Komentar
    Word timestamp;             // Timestamp (Format string YYYY-MM-DD HH:MM:SS)
    int upvotes;                // Jumlah Upvote
    int downvotes;              // Jumlah Downvote
    AddressComment firstChild;  // Pointer ke balasan pertama (Reply)
    AddressComment nextSibling; // Pointer ke komentar selanjutnya di level yang sama
} CommentNode;

/* CommentTree menunjuk ke simpul pertama dalam list komentar (Root Level) */
typedef AddressComment CommentTree;

/* Mengalokasikan memori untuk simpul komentar baru */
/* Mengembalikan NULL jika alokasi gagal */
AddressComment CreateComment(int id, Word author, Word content, Word timestamp);
void DeallocateNode(AddressComment P);

/* --- Primitif Dasar --- */

/* Menambahkan komentar baru ke dalam Tree */
/* Jika parentId == -1, maka komentar ditambahkan sebagai root level comment (sibling dari root lain) */
/* Jika parentId != -1, komentar ditambahkan sebagai child dari node dengan ID tersebut */
void InsertComment(CommentTree *root, int parentId, AddressComment newComment);

/* Mencari alamat node komentar berdasarkan ID secara rekursif */
/* Mengembalikan NULL jika tidak ditemukan */
AddressComment SearchComment(CommentTree root, int id);

/* Menghapus komentar beserta seluruh anak-anaknya (Cascading Delete) */
void DeleteComment(CommentTree *root, int id);

/* --- Utilitas Voting --- */
void addUpvoteComment(AddressComment C);
void removeUpvoteComment(AddressComment C);
void addDownvoteComment(AddressComment C);
void removeDownvoteComment(AddressComment C);
int GetCommentKarma(AddressComment C);

/* --- Traversal & Display --- */

/* Menampilkan seluruh komentar dalam format tree */
/* Format:
   [ID] (Author) Content
      └── [ID] (Author) Reply Content
*/
void PrintCommentTree(CommentTree root, int depth, ListUser *L);

/* Menghitung total komentar dalam tree (termasuk sub-reply) secara rekursif */
int CountTotalComments(CommentTree root);

#endif