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
void createVoteList(VoteList *L);
bool isVoteListEmpty(VoteList L);

/* Insert */
void insertFirstVote(VoteList *L, VoteNode *v);
void insertLastVote(VoteList *L, VoteNode *v);
void insertAtVote(VoteList *L, VoteNode *v, int idx);

/* Delete */
void deleteFirstVote(VoteList *L, VoteNode **removed);
void deleteLastVote(VoteList *L, VoteNode **removed);
void deleteAtVote(VoteList *L, int idx, VoteNode **removed);

/* Linked list utilities */
int voteListLength(VoteList L);

/* Search */
VoteNode *findVote(VoteList L,
                   const char *user_id,
                   TargetType ttype,
                   const char *target_id);

/* Update vote */
void updateVoteType(VoteNode *v, VoteType newVote);

/* Delete berdasarkan parameter voting */
void deleteVoteByParameters(VoteList *L,
                            const char *user_id,
                            TargetType ttype,
                            const char *target_id);

#endif
