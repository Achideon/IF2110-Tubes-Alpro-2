#ifndef LOAD_H
#define LOAD_H

#include "../adt/postlist.h"
#include "../adt/user.h"
#include "../adt/subgrodditlist.h"

extern ListUser *users;
extern PostAddress posts;
extern SubGrodditList *subgroddits;
extern boolean EndWord;
extern Word currentWord;


void loadData();
void loadUser(char* dir_path);
void loadPost(char* dir_path);
void loadSubgroddit(char* dir_path);
#endif