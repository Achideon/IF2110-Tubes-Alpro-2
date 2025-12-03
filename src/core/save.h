#ifndef SAVE_H
#define SAVE_H

#include "../adt/postlist.h"
#include "../adt/user.h"
#include "../adt/subgrodditlist.h"
#include "../adt/voting.h"
#include "../adt/mesinkata.h"
#include "../utils/string.h"
#include "../adt/social.h"
// Save semua data ke dalam folder dengan nama dir_path
void saveData();

// Save User ke dalam file CSV
void saveUser(char* dir_path);

// Save Post ke dalam file CSV
void savePost(char* dir_path);

// Save Subgroddit ke dalam file CSV
void saveSubgroddit(char* dir_path);

// Save Voting ke dalam file CSV
void saveVoting(char* dir_path);

// Save Social ke dalam file CSV
void saveSocial(char* dir_path);
#endif