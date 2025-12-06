#ifndef LOAD_H
#define LOAD_H

#include "../adt/postlist.h"
#include "../adt/user.h"
#include "../adt/subgrodditList.h"
#include "../adt/subgrodditlist.h"
#include "../adt/voting.h"
#include "../utils/string.h"
#include "../adt/social.h"

extern ListUser *users;
extern PostAddress posts;
extern SubGrodditList *subgroddits;
extern VoteList *votes;
extern boolean EndWord;
extern Word currentWord;
extern SocialList socialList; 
extern int nextCommentID[1000];

int loadData();

// Load User dari file CSV
void loadUser(char* dir_path);

// Load Post dari file CSV
void loadPost(char* dir_path);

// Load Subgroddit dari file CSV
void loadSubgroddit(char* dir_path);

// Load Voting dari file CSV
void loadVoting(char*  full_path);

// Load Social dari file CSV
void loadSocial(char* full_path);

// Load Comment dari file CSV
void loadComment(char* full_path);

#endif