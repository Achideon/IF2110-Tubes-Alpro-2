#ifndef SAVE_H
#define SAVE_H

#include "../adt/postlist.h"
#include "../adt/user.h"
#include "../adt/subgrodditlist.h"
#include "../adt/voting.h"
#include "../adt/mesinkata.h"
#include "../utils/string.h"
void saveData();
void saveUser(char* dir_path);
void savePost(char* dir_path);
void saveSubgroddit(char* dir_path);
void saveVoting(char*  full_path);
#endif