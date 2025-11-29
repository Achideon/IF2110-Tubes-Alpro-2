#ifndef VOTING_H
#define VOTING_H

#include <stdbool.h>

typedef enum
{
    POST,
    COMMENT
} TargetType;

typedef enum
{
    UPVOTE,
    DOWNVOTE
} VoteType;

typedef struct VoteNode
{
    char user_id[8];
    TargetType target_type;
    char target_id[8];
    VoteType vote_type;
} VoteNode;

typedef struct NodeVote *AddressVote;

typedef struct NodeVote
{
    VoteNode *info;
    AddressVote next;
} NodeVote;

typedef struct
{
    AddressVote head;
} VoteList;

/* Node dan Vote */
VoteNode *newVote(const char *user_id,
                  TargetType type,
                  const char *target_id,
                  VoteType vote);

AddressVote newNodeVote(VoteNode *v);

/* List dasar */
void createVoteList(VoteList *l);
bool isVoteListEmpty(VoteList l);

/* Insert */
void insertFirstVote(VoteList *l, VoteNode *v);
void insertLastVote(VoteList *l, VoteNode *v);
void insertAtVote(VoteList *l, VoteNode *v, int idx);

/* Delete */
void deleteFirstVote(VoteList *l, VoteNode **removed);
void deleteLastVote(VoteList *l, VoteNode **removed);
void deleteAtVote(VoteList *l, int idx, VoteNode **removed);

/* Linked list utilities */
int voteListLength(VoteList l);

/* Search */
VoteNode *findVote(VoteList l,
                   const char *user_id,
                   TargetType ttype,
                   const char *target_id);

/* Update vote */
void updateVoteType(VoteNode *v, VoteType newVote);

/* Delete berdasarkan parameter voting */
void deleteVoteByParameters(VoteList *l,
                            const char *user_id,
                            TargetType ttype,
                            const char *target_id);

#endif
