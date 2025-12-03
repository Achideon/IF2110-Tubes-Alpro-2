#ifndef VOTING_POST_H
#define VOTING_POST_H

#include "../adt/post.h"
#include "../adt/postlist.h"
#include "../adt/user.h"
#include "../adt/voting.h"
#include "../utils/string.h"

extern ListUser *users;
extern PostAddress posts;
extern VoteList *votes;
extern boolean EndWord;
extern Word currentWord;

/* ----------------------------------------------------------
   VOTING POST
   ---------------------------------------------------------- */

int upvotePost(const char *user_id, const char *post_id);
/* I.S.: user_id dan post_id valid.
   F.S.: vote ditambahkan atau diubah menjadi upvote dan counter diperbarui. */

int downvotePost(const char *user_id, const char *post_id);
/* I.S.: user_id dan post_id valid.
   F.S.: vote ditambahkan atau diubah menjadi downvote dan counter diperbarui. */

int undoVotePost(const char *user_id, const char *post_id);
/* I.S.: user_id dan post_id valid.
   F.S.: vote dihapus jika ada dan counter dikembalikan. */

/* ----------------------------------------------------------
   POST HANDLER
   ---------------------------------------------------------- */

void handleUpvotePost();
/* I.S.: currentWord berada pada token UPVOTE_POST.
   F.S.: post_id dibaca dan upvotePost dijalankan. */

void handleDownvotePost();
/* I.S.: currentWord berada pada token DOWNVOTE_POST.
   F.S.: post_id dibaca dan downvotePost dijalankan. */

void handleUndoVotePost();
/* I.S.: currentWord berada pada token UNDO_VOTE_POST.
   F.S.: post_id dibaca dan undoVotePost dijalankan. */

/* ----------------------------------------------------------
   VOTING COMMENT
   ---------------------------------------------------------- */

int upvoteComment(const char *user_id, const char *post_id, const char *comment_id);
/* I.S.: user_id, post_id, comment_id valid.
   F.S.: vote ditambahkan atau diubah menjadi upvote dan counter diperbarui. */

int downvoteComment(const char *user_id, const char *post_id, const char *comment_id);
/* I.S.: user_id, post_id, comment_id valid.
   F.S.: vote ditambahkan atau diubah menjadi downvote dan counter diperbarui. */

int undoVoteComment(const char *user_id, const char *post_id, const char *comment_id);
/* I.S.: user_id, post_id, comment_id valid.
   F.S.: vote dihapus jika ada dan counter dikembalikan. */

/* ----------------------------------------------------------
   COMMENT HANDLER
   ---------------------------------------------------------- */

void handleUpvoteComment();
/* I.S.: currentWord berada pada token UPVOTE_COMMENT.
   F.S.: post_id dan comment_id dibaca lalu upvoteComment dijalankan. */

void handleDownvoteComment();
/* I.S.: currentWord berada pada token DOWNVOTE_COMMENT.
   F.S.: post_id dan comment_id dibaca lalu downvoteComment dijalankan. */

void handleUndoVoteComment();
/* I.S.: currentWord berada pada token UNDO_VOTE_COMMENT.
   F.S.: post_id dan comment_id dibaca lalu undoVoteComment dijalankan. */

#endif