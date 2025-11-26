#include <stdio.h>
#include "boolean.h"
#include <stdlib.h>
#include <time.h>
#include "user.h"
#include "mesinkata.h"
#include "../utils/string.h"

void createLinkedList (UserAddress *L){
    *L = NULL;
}

UserAddress newUserNode(User val){
    UserAddress L = (UserAddress) malloc(sizeof(ListUser));
    if (L != NULL){
        INFO(L) = val;
        NEXT(L) = NULL;
        ID(L) = 0;
    }
    return L;
}

/*Menghasilkan true jika L kosong dan false jika tidak kosong*/
boolean isUserListEmpty (UserAddress L){
    return (L == NULL);
}

UserAddress insertLastUser(UserAddress *L, User val){
    UserAddress new = newUserNode(val);
    if (new != NULL){
        if (isUserListEmpty(*L)){
            *L = new;
        }else{
            UserAddress Ltemp = *L;
            while (NEXT(Ltemp) != NULL) Ltemp = NEXT(Ltemp);
            NEXT(Ltemp) = new;
            ID(new) = ID(Ltemp) + 1;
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
void addNewUser(ListUser *l, Word username, Word password){
    User newUser;
    createUser(&newUser);
    UserAddress newNode = insertLastUser(&l, newUser);
    snprintf(newNode->info.userID, 7, "USER%03d", ID(newNode));
    WordToString(username, newNode->info.username);
    WordToString(password, newNode->info.password);
}

boolean isValidUsername(ListUser l, Word username, char *userID){
    UserAddress Ltemp = &l;
    boolean found = false;
    while (Ltemp != NULL && !found){
        if (IsSameWord(username, Ltemp->info.username)){
            found = true;
            copyString(userID, Ltemp->info.userID); // bakalan diganti sama strcpy buatan
        } else {
            Ltemp = NEXT(Ltemp);
        }
    }
    return found;
}

boolean isValidPassword(ListUser l, Word password, char *userID){
    UserAddress Ltemp = &l;
    boolean found = false;
    while (Ltemp != NULL && !found){
        if (isStringSame(Ltemp->info.userID, userID)){ // bakalan diganti sama strcmp buatan
            found = true;
        } else {
            Ltemp = NEXT(Ltemp);
        }
    }
    return found && IsSameWord(password, Ltemp->info.password);
}

// Mengecek apakah Username yang akan diregister unik
boolean isUniqueUser(ListUser l, Word username){
    char userID[7]; // variabel fake buat simpen userID
    return !isValidUsername(l, username, userID);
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
        tm_info = localtime(&INFO(P).created_at);

        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);

        printf("ID: %s| Username: %s | Karma: %d | Dibuat: %s | ID Node: %d\n", 
               INFO(P).userID, INFO(P).username, INFO(P).karma, time_buffer, ID(P));
        P = NEXT(P);
        count++;
    }
    printf("Total User Dimuat: %d\n", count);
    printf("==============================================\n");
}