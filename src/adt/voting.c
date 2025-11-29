#include "voting.h"
#include <stdlib.h>
#include <stdio.h>

#include "../utils/string.h"

VoteNode *newVote(const char *user_id,
                  TargetType type,
                  const char *target_id,
                  VoteType vote)
{
    VoteNode *v = (VoteNode *)malloc(sizeof(VoteNode));
    if (v != NULL)
    {
        copyString(v->user_id, user_id);
        v->target_type = type;
        copyString(v->target_id, target_id);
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

void createVoteList(VoteList *l)
{
    l->head = NULL;
}

bool isVoteListEmpty(VoteList l)
{
    return (l.head == NULL);
}

void insertFirstVote(VoteList *l, VoteNode *v)
{
    AddressVote p = newNodeVote(v);
    if (p != NULL)
    {
        p->next = l->head;
        l->head = p;
    }
}

void insertLastVote(VoteList *l, VoteNode *v)
{
    AddressVote p = newNodeVote(v);
    if (p != NULL)
    {
        if (l->head == NULL)
        {
            l->head = p;
        }
        else
        {
            AddressVote last = l->head;
            while (last->next != NULL)
            {
                last = last->next;
            }
            last->next = p;
        }
    }
}

void insertAtVote(VoteList *l, VoteNode *v, int idx)
{
    if (idx == 0)
    {
        insertFirstVote(l, v);
        return;
    }

    AddressVote p = newNodeVote(v);
    if (p == NULL)
        return;

    AddressVote prev = l->head;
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

void deleteFirstVote(VoteList *l, VoteNode **removed)
{
    AddressVote p = l->head;
    *removed = p->info;
    l->head = p->next;
    free(p);
}

void deleteLastVote(VoteList *l, VoteNode **removed)
{
    if (l->head->next == NULL)
    {
        *removed = l->head->info;
        free(l->head);
        l->head = NULL;
    }
    else
    {
        AddressVote prev = NULL;
        AddressVote p = l->head;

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

void deleteAtVote(VoteList *l, int idx, VoteNode **removed)
{
    if (idx == 0)
    {
        deleteFirstVote(l, removed);
        return;
    }

    AddressVote prev = l->head;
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

int voteListLength(VoteList l)
{
    int count = 0;
    AddressVote p = l.head;

    while (p != NULL)
    {
        count++;
        p = p->next;
    }
    return count;
}

VoteNode *findVote(VoteList l,
                   const char *user_id,
                   TargetType ttype,
                   const char *target_id)
{
    AddressVote p = l.head;

    while (p != NULL)
    {
        VoteNode *v = p->info;
        if (isStringSame(v->user_id, user_id) == 0 &&
            v->target_type == ttype &&
            isStringSame(v->target_id, target_id) == 0)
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

void deleteVoteByParameters(VoteList *l,
                            const char *user_id,
                            TargetType ttype,
                            const char *target_id)
{
    AddressVote p = l->head;
    AddressVote prev = NULL;
    int index = 0;

    while (p != NULL)
    {
        VoteNode *v = p->info;
        if (isStringSame(v->user_id, user_id) == 0 &&
            v->target_type == ttype &&
            isStringSame(v->target_id, target_id) == 0)
        {
            VoteNode *removed;
            deleteAtVote(l, index, &removed);
            free(removed);
            return;
        }

        prev = p;
        p = p->next;
        index++;
    }
}