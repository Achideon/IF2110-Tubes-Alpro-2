#include "voting.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

VoteNode *newVote(const char *user_id,
                  TargetType type,
                  const char *target_id,
                  VoteType vote)
{
    VoteNode *v = (VoteNode *)malloc(sizeof(VoteNode));
    if (v != NULL)
    {
        strcpy(v->user_id, user_id);
        v->target_type = type;
        strcpy(v->target_id, target_id);
        v->vote_type = vote;
    }
    return v;
}

AddressVote newNodeVote(VoteNode *v)
{
    AddressVote p = (AddressVote)malloc(sizeof(NodeVote));
    if (p != NULL)
    {
        p->info = v;
        p->next = NULL;
    }
    return p;
}

void createVoteList(VoteList *L)
{
    L->head = NULL;
}

bool isVoteListEmpty(VoteList L)
{
    return (L.head == NULL);
}

void insertFirstVote(VoteList *L, VoteNode *v)
{
    AddressVote p = newNodeVote(v);
    if (p != NULL)
    {
        p->next = L->head;
        L->head = p;
    }
}

void insertLastVote(VoteList *L, VoteNode *v)
{
    AddressVote p = newNodeVote(v);
    if (p != NULL)
    {
        if (L->head == NULL)
        {
            L->head = p;
        }
        else
        {
            AddressVote last = L->head;
            while (last->next != NULL)
            {
                last = last->next;
            }
            last->next = p;
        }
    }
}

void insertAtVote(VoteList *L, VoteNode *v, int idx)
{
    if (idx == 0)
    {
        insertFirstVote(L, v);
        return;
    }

    AddressVote p = newNodeVote(v);
    if (p == NULL)
        return;

    AddressVote prev = L->head;
    int i = 0;

    while (i < idx - 1 && prev != NULL)
    {
        prev = prev->next;
        i++;
    }

    if (prev != NULL)
    {
        p->next = prev->next;
        prev->next = p;
    }
}

void deleteFirstVote(VoteList *L, VoteNode **removed)
{
    AddressVote p = L->head;
    *removed = p->info;
    L->head = p->next;
    free(p);
}

void deleteLastVote(VoteList *L, VoteNode **removed)
{
    if (L->head->next == NULL)
    {
        *removed = L->head->info;
        free(L->head);
        L->head = NULL;
    }
    else
    {
        AddressVote prev = NULL;
        AddressVote p = L->head;

        while (p->next != NULL)
        {
            prev = p;
            p = p->next;
        }

        *removed = p->info;
        prev->next = NULL;
        free(p);
    }
}

void deleteAtVote(VoteList *L, int idx, VoteNode **removed)
{
    if (idx == 0)
    {
        deleteFirstVote(L, removed);
        return;
    }

    AddressVote prev = L->head;
    int i = 0;

    while (i < idx - 1 && prev->next != NULL)
    {
        prev = prev->next;
        i++;
    }

    AddressVote p = prev->next;
    *removed = p->info;
    prev->next = p->next;
    free(p);
}

int voteListLength(VoteList L)
{
    int count = 0;
    AddressVote p = L.head;

    while (p != NULL)
    {
        count++;
        p = p->next;
    }
    return count;
}

VoteNode *findVote(VoteList L,
                   const char *user_id,
                   TargetType ttype,
                   const char *target_id)
{
    AddressVote p = L.head;

    while (p != NULL)
    {
        VoteNode *v = p->info;
        if (strcmp(v->user_id, user_id) == 0 &&
            v->target_type == ttype &&
            strcmp(v->target_id, target_id) == 0)
        {
            return v;
        }
        p = p->next;
    }
    return NULL;
}

void updateVoteType(VoteNode *v, VoteType newVote)
{
    v->vote_type = newVote;
}

void deleteVoteByParameters(VoteList *L,
                            const char *user_id,
                            TargetType ttype,
                            const char *target_id)
{
    AddressVote p = L->head;
    AddressVote prev = NULL;
    int index = 0;

    while (p != NULL)
    {
        VoteNode *v = p->info;
        if (strcmp(v->user_id, user_id) == 0 &&
            v->target_type == ttype &&
            strcmp(v->target_id, target_id) == 0)
        {
            VoteNode *removed;
            deleteAtVote(L, index, &removed);
            free(removed);
            return;
        }

        prev = p;
        p = p->next;
        index++;
    }
}