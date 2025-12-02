#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "authentication.h"
#include "../adt/user.h"
#include "../adt/mesinkata.h"
#include "../utils/string.h"

void registerUser(ListUser *l){
    if(isUserLoggedIn()){
        printf("Anda sudah login! Tidak dapat melakukan registrasi\n");
        printf("Silahkan logout terlebih dahulu\n");
        return;
    }
    printf("Masukkan username:\n");
    STARTWORD();
    if(!EndWord){
        printf("Username tidak boleh ada spasi!\n");
        return;
    }
    Word username = currentWord;
    if(isUniqueUser(*l, username)){
        printf("Maaf, username ");
        PrintWord(username);
        printf(" sudah terdaftar :(\nSilahkan pilih username lain.\n");
        return;
    }

    printf("Masukkan password:\n");
    STARTWORD();
    if(!EndWord){
        printf("Password tidak boleh ada spasi!\n");
        return;
    }
    Word password = currentWord;
    printf("Akun dengan username ");
    PrintWord(username);
    printf(" berhasil didaftarkan! Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur Groddit");
    addNewUser(l, username, password);
}

void login(ListUser l){
    if(isUserLoggedIn()){
        printf("Anda sudah login sebagai %s!\n", getUserByID(l, loginID).username);
        return;
    }
    printf("Masukkan username:\n");
    STARTWORD();
    if(!EndWord){
        printf("Username tidak boleh ada spasi!\n");
        return;
    }
    Word username = currentWord;
    char userID[8];
    if(!isValidUsername(l, username, userID)){
        printf("Username ");
        PrintWord(username);
        printf(" tidak terdaftar!\nSilahkan login kembali\n");
    } else {
        printf("Masukkan password:\n");
        STARTWORD();
        Word password = currentWord;
        if(!isValidPassword(l, password, userID)){
            printf("Password salah! Silahkan coba lagi!");
        } else {
            printf("Selamat datang di Groddit!");
            copyString(loginID, userID);
        }
    }
}

void logout(ListUser l){
    if(!isUserLoggedIn()){
        printf("Anda belum login!\n");
        return;
    }
    printf("Sampai jumpa!");
    loginID[0] = '\0'; // tergantung nanti mau pakai MARK apa
}