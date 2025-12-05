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

/* ----------------------------------------------------------
   VOTING POST
   ---------------------------------------------------------- */

void upvotePost();
/* I.S.: user_id dan post_id valid.
   F.S.: vote ditambahkan atau diubah menjadi upvote dan counter diperbarui. */

void downvotePost();
/* I.S.: user_id dan post_id valid.
   F.S.: vote ditambahkan atau diubah menjadi downvote dan counter diperbarui. */

void undoVotePost();
/* I.S.: user_id dan post_id valid.
   F.S.: vote dihapus jika ada dan counter dikembalikan. */

/* ----------------------------------------------------------
   VOTING COMMENT
   ---------------------------------------------------------- */

void upvoteComment();
/* I.S.: user_id, post_id, comment_id valid.
   F.S.: vote ditambahkan atau diubah menjadi upvote dan counter diperbarui. */

void downvoteComment();
/* I.S.: user_id, post_id, comment_id valid.
   F.S.: vote ditambahkan atau diubah menjadi downvote dan counter diperbarui. */

void undoVoteComment();
/* I.S.: user_id, post_id, comment_id valid.
   F.S.: vote dihapus jika ada dan counter dikembalikan. */

#endif