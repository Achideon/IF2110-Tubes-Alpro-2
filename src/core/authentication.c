#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "../adt/user.h"
#include "../adt/mesinkata.h"
#include "../utils/string.h"

void registerUser(ListUser *l, char *currentID){
    // harus validasi apakah user sudah login atau belum
    printf("Masukkan username:\n");
    STARTWORD();
    if(!EndWord){
        printf("Username tidak boleh ada spasi!\n");
        return;
    }
    Word username = currentWord;
    if(isUniqueUser(*l, username)){
        printf("Maaf, username ");
        printWord(username);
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
    printWord(username);
    printf(" berhasil didaftarkan! Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur Groddit");
    addNewUser(l, username, password);
}

void login(ListUser *l, char *currentID){
    // harus validasi apakah user sudah login atau belum
    printf("Masukkan username:\n");
    STARTWORD();
    if(!EndWord){
        printf("Username tidak boleh ada spasi!\n");
        return;
    }
    Word username = currentWord;
    char userID[8];
    if(!isValidUsername(*l, username, userID)){
        printf("Username ");
        printWord(username);
        printf(" tidak terdaftar!\nSilahkan login kembali\n");
    } else {
        printf("Masukkan password:\n");
        STARTWORD();
        Word password = currentWord;
        if(!isValidPassword(*l, password, userID)){
            printf("Password salah! Silahkan coba lagi!");
        } else {
            printf("Selamat datang di Groddit!");
            copyString(currentID, userID);
        }
    }
}

void logout(ListUser *l, char *currentID){
    // harus validasi apakah user sudah login atau belum
    printf("Sampai jumpa!");
    currentID[0] = '\0'; // tergantung nanti mau pakai MARK apa
}