#ifndef LOAD_H
#define LOAD_H

#include "../adt/postlist.h"
#include "../adt/user.h"

extern UserAddress users;
extern boolean EndWord;
extern Word currentWord;


void loadData();
void loadUser(char* dir_path);
void loadPost();
#endif