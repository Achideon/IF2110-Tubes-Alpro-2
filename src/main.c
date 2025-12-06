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
int nextCommentID[1000] = {0};

char loginID[8] = {'\0'};

void printHeader()
{
    printf("\033[38;5;196m  ▄████ \033[0m ██▀███   ▒█████  ▓█████▄ ▓█████▄  ██▓▄▄▄█████▓\n");
    printf("\033[38;5;196m ██▒ ▀█▒\033[0m▓██ ▒ ██▒▒██▒  ██▒▒██▀ ██▌▒██▀ ██▌▓██▒▓  ██▒ ▓▒\n");
    printf("\033[38;5;196m▒██░▄▄▄░\033[0m▓██ ░▄█ ▒▒██░  ██▒░██   █▌░██   █▌▒██▒▒ ▓██░ ▒░\n");
    printf("\033[38;5;196m░▓█  ██▓\033[0m▒██▀▀█▄  ▒██   ██░░▓█▄   ▌░▓█▄   ▌░██░░ ▓██▓ ░ \n");
    printf("\033[38;5;196m░▒▓███▀▒\033[0m░██▓ ▒██▒░ ████▓▒░░▒████▓ ░▒████▓ ░██░  ▒██▒ ░ \n");
    printf("\033[38;5;196m ░▒   ▒ \033[0m░ ▒▓ ░▒▓░░ ▒░▒░▒░  ▒▒▓  ▒  ▒▒▓  ▒ ░▓    ▒ ░░   \n");
    printf("\033[38;5;196m  ░   ░ \033[0m  ░▒ ░ ▒░  ░ ▒ ▒░  ░ ▒  ▒  ░ ▒  ▒  ▒ ░    ░    \n");
    printf("\033[38;5;196m░ ░   ░ \033[0m  ░░   ░ ░ ░ ░ ▒   ░ ░  ░  ░ ░  ░  ▒ ░  ░      \n");
    printf("\033[38;5;196m      ░ \033[0m   ░         ░ ░     ░       ░     ░           \n");
    printf("\033[38;5;196m        \033[0m                   ░       ░                   \n");
    printf("\n               G R O D D I T   C L I\n");
    printf("============================================================\n\n");
}

void printExitAscii()
{
    printf("  ██████  ▄▄▄       ███▄ ▄███▓ ██▓███   ▄▄▄       ██▓    ▄▄▄██▀▀▀█    ██  ███▄ ▄███▓ ██▓███   ▄▄▄      \n");
    printf("▒██    ▒ ▒████▄    ▓██▒▀█▀ ██▒▓██░  ██▒▒████▄    ▓██▒      ▒██   ██  ▓██▒▓██▒▀█▀ ██▒▓██░  ██▒▒████▄    \n");
    printf("░ ▓██▄   ▒██  ▀█▄  ▓██    ▓██░▓██░ ██▓▒▒██  ▀█▄  ▒██▒      ░██  ▓██  ▒██░▓██    ▓██░▓██░ ██▓▒▒██  ▀█▄  \n");
    printf("  ▒   ██▒░██▄▄▄▄██ ▒██    ▒██ ▒██▄█▓▒ ▒░██▄▄▄▄██ ░██░   ▓██▄██▓ ▓▓█  ░██░▒██    ▒██ ▒██▄█▓▒ ▒░██▄▄▄▄██ \n");
    printf("▒██████▒▒ ▓█   ▓██▒▒██▒   ░██▒▒██▒ ░  ░ ▓█   ▓██▒░██░    ▓███▒  ▒▒█████▓ ▒██▒   ░██▒▒██▒ ░  ░ ▓█   ▓██▒\n");
    printf("▒ ▒▓▒ ▒ ░ ▒▒   ▓▒█░░ ▒░   ░  ░▒▓▒░ ░  ░ ▒▒   ▓▒█░░▓      ▒▓▒▒░  ░▒▓▒ ▒ ▒ ░ ▒░   ░  ░▒▓▒░ ░  ░ ▒▒   ▓▒█░\n");
    printf("░ ░▒  ░ ░  ▒   ▒▒ ░░  ░      ░░▒ ░       ▒   ▒▒ ░ ▒ ░    ▒ ░▒░  ░░▒░ ░ ░ ░  ░      ░░▒ ░       ▒   ▒▒ ░\n");
    printf("░  ░  ░    ░   ▒   ░      ░   ░░         ░   ▒    ▒ ░    ░ ░ ░   ░░░ ░ ░ ░      ░   ░░         ░   ▒   \n");
    printf("      ░        ░  ░       ░                  ░  ░ ░      ░   ░     ░            ░                  ░  ░\n\n");
}

void printCommandList()
{
    printf("\n==================== COMMAND LIST ====================\n");
    printf("Gunakan command berikut untuk menjalankan fitur:\n\n");

    printf("Authentication:\n");
    printf("  REGISTER\n  LOGIN\n  LOGOUT\n  PROFILE <user_id>\n\n");

    printf("Social:\n");
    printf("  FOLLOW <user_id>\n  UNFOLLOW <user_id>\n");
    printf("  FOLLOWER <user_id>\n  FOLLOWING <user_id>\n\n");

    printf("Post:\n");
    printf("  POST\n  VIEW_POST <post_id>\n  DELETE_POST <post_id>\n\n");

    printf("Comment:\n");
    printf("  COMMENT <post_id>\n  DELETE_COMMENT <post_id> <comment_id>\n\n");

    printf("Voting:\n");
    printf("  UPVOTE_POST <post_id>\n  DOWNVOTE_POST <post_id>\n");
    printf("  UNDO_VOTE_POST <post_id>\n");
    printf("  UPVOTE_COMMENT <post_id> <comment_id>\n");
    printf("  DOWNVOTE_COMMENT <post_id> <comment_id>\n");
    printf("  UNDO_VOTE_COMMENT <post_id> <comment_id>\n\n");

    printf("Subgroddit:\n");
    printf("  CREATE_SUBGRODDIT\n  VIEW_SUBGRODDIT <name>\n\n");

    printf("System:\n");
    printf("  SAVE\n  LOAD\n  HELP\n  QUIT\n");
    printf("========================================================\n\n");
}

void printHelp()
{
    printf("\n==================== GRODDIT HELP ====================\n");
    printf("Groddit adalah aplikasi forum mini berbasis CLI yang dibuat\n");
    printf("untuk Tugas Besar IF2110 Algoritma dan Pemrograman 2.\n\n");
    printf("Dalam aplikasi ini, Anda dapat:\n");
    printf("- Membuat akun dan login\n");
    printf("- Mengikuti pengguna lain (Follow/Unfollow)\n");
    printf("- Membuat posting dan komentar\n");
    printf("- Memberi Upvote/Downvote pada post atau komentar\n");
    printf("- Membatalkan vote sebelumnya (Undo)\n");
    printf("- Membuat dan melihat Subgroddit\n");
    printf("- Mendapat rekomendasi teman\n");
    printf("- Menyimpan dan memuat seluruh data program\n\n");

    printf("Untuk mengetahui daftar command, gunakan VIEW_COMMAND\n");
    printf("========================================================\n\n");
}

void headerSection(const char *title)
{
    printf("\n---------- \033[38;5;13m%s\033[0m ----------\n\n", title);
}

int main()
{
    printHeader();

    int load_success = loadData();
    if (!load_success)
        return 0;

    if (subgroddits == NULL)
    {
        subgroddits = malloc(sizeof(SubGrodditList));
        if (subgroddits != NULL)
            createSubGrodditList(subgroddits);
    }

    if (posts == NULL)
        CreatePostList(&posts);

    boolean running = true;

    while (running)
    {
        printf(">> \033[38;5;50m");
        STARTWORD();
        printf("\033[0m");
        Word command = currentWord;

        if (IsSameWord(command, "REGISTER\0"))
        {
            headerSection("REGISTER");
            registerUser(users);
        }
        else if (IsSameWord(command, "LOGIN\0"))
        {
            headerSection("LOGIN");
            login(*users);
        }
        else if (IsSameWord(command, "LOGOUT\0"))
        {
            headerSection("LOGOUT");
            logout(*users);
        }
        else if (IsSameWord(command, "PROFILE\0"))
        {
            ADVWORD();
            headerSection("PROFILE");
            profile(currentWord);
        }
        else if (IsSameWord(command, "FOLLOW\0"))
        {
            ADVWORD();
            headerSection("FOLLOW");
            follow(currentWord, loginID);
        }
        else if (IsSameWord(command, "UNFOLLOW\0"))
        {
            ADVWORD();
            headerSection("UNFOLLOW");
            unfollow(currentWord, loginID);
        }
        else if (IsSameWord(command, "FOLLOWER\0"))
        {
            ADVWORD();
            headerSection("FOLLOWER");
            follower(currentWord);
        }
        else if (IsSameWord(command, "FOLLOWING\0"))
        {
            ADVWORD();
            headerSection("FOLLOWING");
            following(currentWord);
        }
        else if (IsSameWord(command, "FRIEND_RECOMMENDATION\0"))
        {
            headerSection("RECOMMENDATION");
            printFriendRecommendations(loginID);
        }
        else if (IsSameWord(command, "POST\0"))
        {
            headerSection("POST");
            commandPost();
        }
        else if (IsSameWord(command, "VIEW_POST\0"))
        {
            ADVWORD();
            headerSection("VIEW POST");
            commandViewPost();
        }
        else if (IsSameWord(command, "DELETE_POST\0"))
        {
            headerSection("DELETE POST");
            commandDeletePost();
        }
        else if (IsSameWord(command, "COMMENT\0"))
        {
            headerSection("COMMENT");
            commandComment();
        }
        else if (IsSameWord(command, "DELETE_COMMENT\0"))
        {
            headerSection("DELETE COMMENT");
            commandDeleteComment();
        }
        else if (IsSameWord(command, "CREATE_SUBGRODDIT\0"))
        {
            headerSection("CREATE SUBGRODDIT");
            createSubgroddit();
        }
        else if (IsSameWord(command, "VIEW_SUBGRODDIT\0"))
        {
            headerSection("VIEW SUBGRODDIT");
            viewSubgroddit();
        }
        else if (IsSameWord(command, "UPVOTE_POST\0"))
        {
            ADVWORD();
            headerSection("UPVOTE POST");
            upvotePost();
        }
        else if (IsSameWord(command, "DOWNVOTE_POST\0"))
        {
            ADVWORD();
            headerSection("DOWNVOTE POST");
            downvotePost();
        }
        else if (IsSameWord(command, "UNDO_VOTE_POST\0"))
        {
            ADVWORD();
            headerSection("UNDO VOTE POST");
            undoVotePost();
        }
        else if (IsSameWord(command, "UPVOTE_COMMENT\0"))
        {
            ADVWORD();
            headerSection("UPVOTE COMMENT");
            upvoteComment();
        }
        else if (IsSameWord(command, "DOWNVOTE_COMMENT\0"))
        {
            ADVWORD();
            headerSection("DOWNVOTE COMMENT");
            downvoteComment();
        }
        else if (IsSameWord(command, "UNDO_VOTE_COMMENT\0"))
        {
            ADVWORD();
            headerSection("UNDO VOTE COMMENT");
            undoVoteComment();
        }
        else if (IsSameWord(command, "SAVE\0"))
        {
            headerSection("SAVE");
            saveData();
            printf("Data berhasil disimpan!\n");
        }
        else if (IsSameWord(command, "LOAD\0"))
        {
            headerSection("LOAD");
            loadData();
        }
        else if (IsSameWord(command, "HELP\0"))
        {
            printHelp();
        }
        else if (IsSameWord(command, "VIEW_COMMAND\0"))
        {
            printCommandList();
        }
        else if (IsSameWord(command, "QUIT\0"))
        {
            printExitAscii();
            running = false;
        }
        else
        {
            printf("Command tidak dikenal. Ketik HELP untuk bantuan.\n");
        }
    }

    return 0;
}
