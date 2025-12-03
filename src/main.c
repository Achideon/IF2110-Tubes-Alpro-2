#include <stdio.h>

#include "main.h"
#include "adt/boolean.h"
#include "core/save.h"
#include "adt/mesinkata.h"
#include "adt/user.h"
#include "core/authentication.h"
#include "core/load.h"
#include "core/subgrodditManager.h"   

ListUser *users = NULL;
PostAddress posts = NULL;
SubGrodditList *subgroddits = NULL;
VoteList *votes = NULL;
SocialList socialList = NULL;

char loginID[8] = {'\0'};

int main() {
    
    // printf("================================================================\n");
    // printf(" Welcome to Algorithm and Programming 2 Course!\n");
    // printf(" We hope you enjoy the journey of completing this final project.\n");
    // printf(" Good Luck!\n");
    // printf("================================================================\n");
    // printf("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⠀⠤⠤⠤⠀⣀⠀⠀⠀⠀⠀⠀⠀\n");
    // printf("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡠⠐⢉⠴⣚⠉⣙⠢⢄⡤⢞⡂⢀⣐⢄⠀⠀\n");
    // printf("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡔⡤⣞⢁⠊⢀⣀⠐⢿⡄⠰⢁⡀⠈⠺⣦⢡⠀\n");
    // printf("⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⣿⣗⣟⡸⠀⠻⡿⠃⢸⣇⢃⠿⠿⠀⠀⣽⢸⠀\n");
    // printf("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠁⠀⠈⠙⢷⣴⡀⠀⠠⣪⣾⣷⡄⡀⠠⣐⢕⠁⠀\n");
    // printf("⠀⢰⡦⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠙⠲⡖⠓⠉⠁⠈⠉⠒⠀⠈⢸⠀⠀\n");
    // printf("⢶⣿⣷⣤⢀⣀⡀⠀⠀⣏⡑⠢⢄⠀⠀⠀⠈⠐⠀⠐⠀⠀⠀⠀⠀⡸⡀⠀\n");
    // printf("⠛⠛⠛⠟⠀⠤⠤⠌⢉⠀⠈⠓⢬⣿⣦⡤⣤⣤⠤⠤⣤⣤⣤⣤⣚⣔⣄⠀\n");
    // printf("⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⡤⠂⠀⠀⢀⠤⠤⢄⡨⠔⠒⢍⠉⢁⣯⡆\n");
    // printf("⠀⠀⠀⠀⠀⠀⠀⠀⠀⡗⢤⡤⣬⠀⠀⠀⢇⠀⠀⠀⠁⠀⠀⡸⢰⣿⣿⡿\n");
    // printf("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⢌⡿⣽⡀⠀⠀⠈⠒⢄⡀⠀⢀⠔⠁⠈⠙⡋⠀\n");
    // printf("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠑⠳⢧⣠⣤⣄⣠⣀⣈⣱⡥⠤⠴⠦⠴⠃⠀\n");
    // printf("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢹⣿⣿⠀⣿⣿⣿⣄⠀⠀⠀⠀⠀⠀\n");
    // printf("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⠉⠉⠀⠈⠉⠉⠉⠀⠀⠀⠀⠀⠀\n");
    // printf("          \\(^_^)/  You got this!\n");
    int load_success = loadData();
    boolean running = true;
    if (!load_success) return 0;

    while (running) {
        // menerima input
        printf(">> ");
        STARTWORD();
        Word command = currentWord;

        // AUTHENTICATION
        if (IsSameWord(command, "REGISTER\0")) {
            registerUser(users);
        }
        else if (IsSameWord(command, "LOGIN\0")) {
            login(*users);
        }
        else if (IsSameWord(command, "LOGOUT\0")) {
            logout(*users);
        }
        else if (IsSameWord(command, "SAVE\0")) {
            saveData();
            printf("Data berhasil disimpan!\n");
        }
        else if (IsSameWord(command, "FOLLOW\0")) {
            ADVWORD();
            follow(socialList, currentWord, loginID);
        }
        else if (IsSameWord(command, "UNFOLLOW\0")) {
            ADVWORD();
            unfollow(socialList, currentWord, loginID);
        }
        else if (IsSameWord(command, "FOLLOWER\0")) {
            ADVWORD();
            follower(currentWord);
        }
        else if (IsSameWord(command, "FOLLOWING\0")) {
            ADVWORD();
            following(currentWord);
        }
        else if (IsSameWord(command, "CREATE_SUBGRODDIT\0")) {
            // ⬅️ command untuk bikin subgroddit baru
            handleCreateSubgroddit();
        }
        else if (IsSameWord(command, "VIEW_SUBGRODDIT\0")) {
            // ⬅️ command untuk lihat post di suatu subgroddit
            handleViewSubgroddit();
        }
        else if (IsSameWord(command, "QUIT\0")) {
            printf("Quitting the program...\n");
            running = false;
        }
        // ERROR-HANDLING
        else {
            printf("Command tidak terdaftar!\n");
        }
    }

    return 0;
}
