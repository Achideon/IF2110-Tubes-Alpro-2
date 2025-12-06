#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "authentication.h"
#include "../adt/user.h"
#include "../adt/mesinkata.h"
#include "../utils/string.h"
#include "fitur_post.h"
#include "../adt/postlist.h"
#include "../adt/social.h"

void registerUser()
{
    if (isUserLoggedIn())
    {
        printf("Anda sudah login! Tidak dapat melakukan registrasi\n");
        printf("Silahkan logout terlebih dahulu\n");
        return;
    }
    printf("Masukkan username:\n");
    printf(">> \033[38;5;154m");
    STARTWORD();
    printf("\033[0m");
    if (!EndWord)
    {
        printf("Username tidak boleh ada spasi!\n");
        return;
    }
    Word username = currentWord;
    if (!isUniqueUser(username))
    {
        printf("Maaf, username ");
        PrintWord(username);
        printf(" sudah terdaftar :(\nSilahkan pilih username lain.\n");
        return;
    }

    printf("Masukkan password:\n");
    printf(">> \033[38;5;16m");
    STARTWORD();
    printf("\033[0m");
    if (!EndWord)
    {
        printf("Password tidak boleh ada spasi!\n");
        return;
    }
    Word password = currentWord;
    printf("Akun dengan username ");
    PrintWord(username);
    printf(" berhasil didaftarkan! Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur Groddit\n");
    addNewUser(username, password);
}

void login()
{
    if (isUserLoggedIn())
    {
        printf("Anda sudah login sebagai %s!\n", getUserByID(loginID).username);
        return;
    }
    printf("Masukkan username:\n");
    printf(">> \033[38;5;154m");
    STARTWORD();
    printf("\033[0m");
    if (!EndWord)
    {
        printf("Username tidak boleh ada spasi!\n");
        return;
    }
    Word username = currentWord;
    char userID[8];
    if (!isValidUsername(username, userID))
    {
        printf("Username ");
        PrintWord(username);
        printf(" tidak terdaftar!\nSilahkan login kembali\n");
    }
    else
    {
        printf("Masukkan password:\n");
        printf(">> \033[38;5;16m");
        STARTWORD();
        printf("\033[0m");
        Word password = currentWord;
        if (!isValidPassword(password, userID))
        {
            printf("Password salah! Silahkan coba lagi!\n");
        }
        else
        {
            printf("Selamat datang di Groddit!\n");
            copyString(loginID, userID);
        }
    }
}

void logout()
{
    if (!isUserLoggedIn())
    {
        printf("Anda belum login!\n");
        return;
    }
    printf("Sampai jumpa!\n");
    loginID[0] = '\0'; // tergantung nanti mau pakai MARK apa
}

// masih WIP
void profile(Word username)
{
    if (loginID[0] == '\0')
    {
        printf("Anda belum login! Silakan login untuk mengakses fitur ini.\n");
        return;
    }

    char UserID[8];

    if (isValidUsername(username, UserID))
    {
        User query = getUserByID(UserID);
        printf("\nUSER PROFILE : ");
        PrintWord(username);
        printf("\n");
        printf("---------------------\n");
        printf("ID : \033[38;5;105m%s\033[0m\n", query.userID);
        printf("Karma: \033[38;5;105m%d\033[0m\n", query.karma);
        char printTime[25];
        strftime(printTime, sizeof(printTime), "%Y-%m-%d %H:%M:%S", localtime(&query.created_at));
        printf("Account Created:: \033[38;5;105m%s\033[0m\n", printTime);
        printf("Posts: \033[38;5;105m%d\033[0m\n", countUserPosts(UserID));
        printf("Comments: \033[38;5;105m%d\033[0m\n", countUserCommentsAllComments(UserID));
        printf("Followers: \033[38;5;105m%d\033[0m\n", countUserFollowers(UserID));
        printf("Following: \033[38;5;105m%d\033[0m\n", countUserFollowing(UserID));

        Social *userSocial = searchSocialByUserID(socialList, loginID);
        if (userSocial != NULL)
            printf("\nAnda mengikuti pengguna ini.\n");

        printRecentPosts(UserID);
    }
    else
    {
        printf("Tidak ada pengguna dengan username ");
        PrintWord(username);
        printf(". Harap periksa masukan Anda!\n");
    }
}

int countUserComments(char *user_id, CommentTree root)
{
    if (root == NULL)
        return 0;

    int count = 0;

    char author_str[10];
    WordToString(root->author, author_str);

    if (isStringSame(author_str, user_id))
    {
        count++;
    }

    return count + countUserComments(user_id, root->firstChild) + countUserComments(user_id, root->nextSibling);
}

int countUserCommentsAllComments(char *user_id)
{
    int total = 0;
    PostAddress curr = posts;

    while (curr != NULL)
    {
        total += countUserComments(user_id, curr->info.comments);
        curr = curr->next;
    }

    return total;
}