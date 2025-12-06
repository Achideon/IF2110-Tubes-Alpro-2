#ifndef __MAIN_H__
#define __MAIN_H__
#include <stdio.h>
#include "adt/user.h"
#include "adt/postlist.h"
#include "adt/subgrodditList.h"
#include "adt/voting.h"
#include "adt/social.h"

extern ListUser *users;
extern PostAddress posts;
extern SubGrodditList *subgroddits;
extern VoteList *votes;
extern SocialList socialList;
extern int nextCommentID[1000];
#endif