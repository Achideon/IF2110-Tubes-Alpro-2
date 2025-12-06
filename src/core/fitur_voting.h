#ifndef FITUR_VOTING_H
#define FITUR_VOTING_H

#include "../adt/post.h"
#include "../adt/postlist.h"
#include "../adt/comment.h"
#include "../adt/user.h"
#include "../adt/voting.h"
#include "../utils/string.h"

extern ListUser *users;
extern PostAddress posts;
extern VoteList *votes;
extern boolean EndWord;
extern Word currentWord;

// Memvalidasi post_id dan mengembalikan vote user pada post tersebut (jika ada).
VoteNode *validatePostVote(Post **out_post, char *post_id);

// Memvalidasi post_id & comment_id dan mengembalikan vote user pada komentar tersebut (jika ada).
VoteNode *validateCommentVote(Post **out_post, AddressComment *out_comment, char *post_id, char *comment_id);

// Memberikan atau mengubah vote user pada sebuah post menjadi upvote.
void upvotePost();

// Memberikan atau mengubah vote user pada sebuah post menjadi downvote.
void downvotePost();

// Menghapus vote user pada post jika sebelumnya pernah memberi vote.
void undoVotePost();

// Memberikan atau mengubah vote user pada sebuah komentar menjadi upvote.
void upvoteComment();

// Memberikan atau mengubah vote user pada sebuah komentar menjadi downvote.
void downvoteComment();

// Menghapus vote user pada komentar jika sebelumnya pernah memberi vote.
void undoVoteComment();

#endif