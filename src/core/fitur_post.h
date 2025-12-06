#ifndef FITUR_POST_CORE_H
#define FITUR_POST_CORE_H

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
extern int nextCommentID[1000];

int countUserPosts(char *user_id);
void printRecentPosts(char *user_id);

void commandPost();
void commandViewPost();
void commandDeletePost();
void commandComment();
void commandDeleteComment();

#endif