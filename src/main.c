#include <stdio.h>
#include <stdlib.h>

#include "main.h"
#include "adt/boolean.h"
#include "core/save.h"
#include "adt/mesinkata.h"
#include "adt/user.h"
#include "core/authentication.h"
#include "core/load.h"
#include "adt/post.h"
#include "core/fitur_post.h"
#include "core/subgroddit.h"
#include "core/subgrodditManager.h"
#include "core/fitur_voting.h"
#include "core/recommendation.h"

ListUser *users = NULL;
PostNode *posts = NULL;
SubGrodditList *subgroddits = NULL;
VoteList *votes = NULL;
SocialList socialList = NULL;
int nextCommentID = 1;

char loginID[8] = {'\0'};

int main()
{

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
    if (!load_success)
        return 0;
    if (subgroddits == NULL)
    {
        subgroddits = (SubGrodditList *)malloc(sizeof(SubGrodditList));
        if (subgroddits != NULL)
        {
            createSubGrodditList(subgroddits);
        }
    }

    // Inisialisasi PostAddress (jika posts = NULL)
    if (posts == NULL)
        CreatePostList(&posts);
    while (running)
    {
        // menerima input
        printf(">> ");
        STARTWORD();
        Word command = currentWord;
        // AUTHENTICATION
        if (IsSameWord(command, "REGISTER\0"))
        {
            registerUser(users);
        }
        else if (IsSameWord(command, "LOGIN\0"))
        {
            login(*users);
        }
        else if (IsSameWord(command, "LOGOUT\0"))
        {
            logout(*users);
        }
        else if (IsSameWord(command, "PROFILE\0"))
        {
            ADVWORD();
            profile(currentWord);
        }
        else if (IsSameWord(command, "FOLLOW\0"))
        {
            ADVWORD();
            follow(currentWord, loginID);
        }
        else if (IsSameWord(command, "UNFOLLOW\0"))
        {
            ADVWORD();
            unfollow(currentWord, loginID);
        }
        else if (IsSameWord(command, "FOLLOWER\0"))
        {
            ADVWORD();
            follower(currentWord);
        }
        else if (IsSameWord(command, "FOLLOWING\0"))
        {
            ADVWORD();
            following(currentWord);
        }
        else if (IsSameWord(command, "FRIEND_RECOMMENDATION\0"))
        {
            printFriendRecommendations(loginID);
        }
        else if (IsSameWord(command, "POST\0"))
        {
            commandPost();
        }
        else if (IsSameWord(command, "VIEW_POST\0"))
        {
            commandViewPost();
        }
        else if (IsSameWord(command, "DELETE_POST\0"))
        {
            commandDeletePost();
        }
        else if (IsSameWord(command, "COMMENT\0"))
        {
            commandComment();
        }
        else if (IsSameWord(command, "DELETE_COMMENT\0"))
        {
            commandDeleteComment();
        }
        else if (IsSameWord(command, "CREATE_SUBGRODDIT\0"))
        {
            createSubgroddit();
        }
        else if (IsSameWord(command, "VIEW_SUBGRODDIT\0"))
        {
            viewSubgroddit();
        }
        else if (IsSameWord(command, "UPVOTE_POST\0"))
        {
            ADVWORD();
            upvotePost();
        }
        else if (IsSameWord(command, "DOWNVOTE_POST\0"))
        {
            ADVWORD();
            downvotePost();
        }
        else if (IsSameWord(command, "UNDO_VOTE_POST\0"))
        {
            ADVWORD();
            undoVotePost();
        }
        else if (IsSameWord(command, "UPVOTE_COMMENT\0"))
        {
            ADVWORD();
            upvoteComment();
        }
        else if (IsSameWord(command, "DOWNVOTE_COMMENT\0"))
        {
            ADVWORD();
            downvoteComment();
        }
        else if (IsSameWord(command, "UNDO_VOTE_COMMENT\0"))
        {
            ADVWORD();
            undoVoteComment();
        }
        else if (IsSameWord(command, "SAVE\0"))
        {
            saveData();
            printf("Data berhasil disimpan!\n");
        }
        else if (IsSameWord(command, "LOAD\0"))
        {
            int load_success = loadData();
            if (load_success)
            {
                printf("Data berhasil dimuat ulang!\n");
            }
            else
            {
                printf("Gagal memuat ulang data.\n");
            }
        }
        else if (IsSameWord(command, "QUIT\0"))
        {
            printf("Quitting the program...\n");
            running = false;
        }
        // ERROR-HANDLING
        else
        {
            printf("Command tidak terdaftar!\n");
        }
    }

    return 0;
}
