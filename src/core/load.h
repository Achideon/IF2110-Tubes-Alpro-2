#ifndef LOAD_H
#define LOAD_H

#include "../adt/postlist.h"
#include "../adt/user.h"
#include "../adt/subgrodditlist.h"
#include "../adt/voting.h"
#include "../utils/string.h"

extern ListUser *users;
extern PostAddress posts;
extern SubGrodditList *subgroddits;
extern VoteList *votes;
extern boolean EndWord;
extern Word currentWord;

int loadData();
void loadUser(char* dir_path);
void loadPost(char* dir_path);
void loadSubgroddit(char* dir_path);
void loadVoting(char*  full_path);
void loadSocial(char* full_path);
void loadComment(char* full_path);
#endif