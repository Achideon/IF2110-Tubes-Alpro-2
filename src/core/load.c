#define _XOPEN_SOURCE

#include <stdio.h>
#include <string.h> 
#include <time.h> 
#include "../adt/mesinkata.h"
#include "load.h"
#include "../adt/user.h"


void loadData(){
    printf("Masukkan nama folder penyimpanan: ");
    STARTWORD();
    char dir_path[NMax];
    WordToString(currentWord, dir_path);
    char full_path[NMax * 2];

    sprintf(full_path, "../%s/user.csv", dir_path);

    loadUser(full_path);
}

void loadUser(char* full_path){
    boolean valid_karma;
    User newUser;
    
    char timestampStr[NMax * 2]; 
    struct tm tm_info;

    STARTWORDFILE(full_path);

    for (int i = 0; i < 5; i++) {
        if (!EndWordFile) {
            ADVWORDFILE(); 
        }
    }

   
    while (!EndWordFile) {
        createUser(&newUser);

        WordToString(currentWord, newUser.userID);
        ADVWORDFILE();

        WordToString(currentWord, newUser.username);
        ADVWORDFILE();

        WordToString(currentWord, newUser.password);
        ADVWORDFILE();

        newUser.karma = WordToInt(currentWord, &valid_karma);
        ADVWORDFILE(); 

        WordToString(currentWord, timestampStr);
        if (strptime(timestampStr, "%Y-%m-%d %H:%M:%S", &tm_info) == NULL) {
             newUser.created_at = (time_t)0;
        } else {
             newUser.created_at = mktime(&tm_info);
        }

        ADVWORDFILE();

        insertLastUser(&users, newUser); 
        
        printf("User dimuat: %s, Karma: %d\n", newUser.username, newUser.karma);
    }

    printUserList(users);
}

// int main(){
//     loadData();
//     return 0;
// }