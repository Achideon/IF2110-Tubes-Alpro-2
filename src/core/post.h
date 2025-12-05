#ifndef POST_CORE_H
#define POST_CORE_H

/* Include ADT */
#include "../adt/boolean.h"
#include "../adt/mesinkata.h"
#include "../adt/post.h"
#include "../adt/postlist.h"
#include "../adt/subgroddit.h"
#include "../adt/subgrodditList.h"
#include "../adt/user.h"
#include "../adt/comment.h"
#include "../utils/string.h"

/* GLOBAL VARS */
extern ListUser *users;
extern PostNode *posts;
extern SubGrodditList *subgroddits;
extern char loginID[8];

/* Mesin Kata Globals */
extern Word currentWord;
extern boolean EndWord;
extern char currentChar;

/* COMMENT GLOBALS & HELPERS */
static int nextCommentID = 1;

boolean getPost(PostAddress L, char *post_id, Post *outputPost);
boolean isPostExist(PostAddress L, char *post_id);
char *currentWordToString();

void commandPost();
void commandViewPost();
void commandDeletePost();
void commandComment();
void commandDeleteComment();

#endif