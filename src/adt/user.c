#include <stdio.h>
#include "boolean.h"
#include <stdlib.h>
#include <time.h>
#include "user.h"
#include "mesinkata.h"
#include "../utils/string.h"

void createLinkedList (ListUser *L){
    L = NULL;
}

UserAddress newUserNode(User val){
    UserAddress L = (UserAddress) malloc(sizeof(ListUser));
    if (L != NULL){
        UL_INFO(L) = val;
        UL_NEXT(L) = NULL;
        UL_ID(L) = 1;
    }
    return L;
}

/*Menghasilkan true jika L kosong dan false jika tidak kosong*/
boolean isUserListEmpty (UserAddress L){
    return (L == NULL);
}

UserAddress insertLastUser(ListUser **L, User val){
    UserAddress new = newUserNode(val);
    if (new != NULL){
        if (isUserListEmpty(users)){
            users = new;
        }else{
            UserAddress Ltemp = *L;
            while (UL_NEXT(Ltemp) != NULL) Ltemp = UL_NEXT(Ltemp);
            UL_NEXT(Ltemp) = new;
            UL_ID(new) = UL_ID(Ltemp) + 1;
        }
    } 
    return new;
}

void createUser(User *user){
    user->userID[0] = '\0';
    user->username[0] = '\0';
    user->password[0] = '\0';
    user->karma = 0;
    user->created_at = time(NULL);
}

// I.S. l harus terdefinisi, dan username unik
// F.S. Mengeluarkan l di mana pengguna telah membuat akun baru
void addNewUser(Word username, Word password){
    User newUser;
    createUser(&newUser);
    UserAddress newNode = insertLastUser(&users, newUser);
    snprintf(newNode->info.userID, 8, "USER%03d", UL_ID(newNode));
    printf("DEBUG: Assigned userID %s to new user\n", newNode->info.userID);
    WordToString(username, newNode->info.username);
    WordToString(password, newNode->info.password);
}

void addUserKarma(char *userID, int like){
    User temp = getUserByID(userID);
    temp.karma += like;
}

boolean isValidUsername(Word username, char *userID){
    UserAddress Ltemp = users;
    boolean found = false;
    while (Ltemp != NULL && !found){
        if (IsSameWord(username, Ltemp->info.username)){
            found = true;
            copyString(userID, Ltemp->info.userID); // bakalan diganti sama strcpy buatan
        } else {
            Ltemp = UL_NEXT(Ltemp);
        }
    }
    return found;
}

boolean isValidPassword(Word password, char *userID){
    UserAddress Ltemp = users;
    boolean found = false;
    while (Ltemp != NULL && !found){
        if (isStringSame(Ltemp->info.userID, userID)){ // bakalan diganti sama strcmp buatan
            found = true;
        } else {
            Ltemp = UL_NEXT(Ltemp);
        }
    }
    return found && IsSameWord(password, Ltemp->info.password);
}

// Mengecek apakah Username yang akan diregister unik
boolean isUniqueUser(Word username){
    char userID[8]; // variabel fake buat simpen userID
    return !isValidUsername(username, userID);
}

// Buat debugging
void printUserList(UserAddress L) {
    printf("\n\n=============== DATA USER DIMUAT ===============\n");
    if (isUserListEmpty(L)) {
        printf("List user kosong. Tidak ada data yang dimuat.\n");
        return;
    }

    UserAddress P = L;
    int count = 0;
    
    char time_buffer[25]; 
    struct tm *tm_info;

    while (P != NULL) {
        tm_info = localtime(&UL_INFO(P).created_at);

        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);

        printf("UL_ID: %s| Username: %s | Karma: %d | Dibuat: %s | UL_ID Node: %d\n", 
               UL_INFO(P).userID, UL_INFO(P).username, UL_INFO(P).karma, time_buffer, UL_ID(P));
        P = UL_NEXT(P);
        count++;
    }
    printf("Total User Dimuat: %d\n", count);
    printf("==============================================\n");
}

User getUserByID(char* userID){
    UserAddress Ltemp = users; boolean found = false;
    while (Ltemp != NULL && !found){
        if (isStringSame(Ltemp->info.userID, userID)){ // bakalan diganti sama strcmp buatan
            found = true;
        } else {
            Ltemp = UL_NEXT(Ltemp);
        }
    }
    if(found) return Ltemp->info;
    printf("User tidak ditemukan!\n");
    User emptyUser;
    createUser(&emptyUser);
    return emptyUser;
}

boolean isUserLoggedIn(){
    if(loginID[0] == '\0') return false;
    return true;
}