#ifndef __MAIN_H__
#define __MAIN_H__
#include <stdio.h>
#include "adt/user.h"
#include "adt/postlist.h"
#include "adt/subgrodditlist.h"
#include "adt/voting.h"
#include "adt/social.h"

extern ListUser *users;
extern PostAddress posts;
extern SubGrodditList *subgroddits;
extern VoteList *votes;
extern SocialList socialList;
#endif