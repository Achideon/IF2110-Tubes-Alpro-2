#include <stdio.h>
#include "boolean.h"
#include <stdlib.h>
#include <time.h>
#include "user.h"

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
boolean isLinkedListEmpty (UserAddress L){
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
    user->user_id[0] = '\0';
    user->username[0] = '\0';
    user->password[0] = '\0';
    user->karma = 0;
    user->created_at = time(NULL);
}

// I.S. l harus terdefinisi, dan username unik
// F.S. Mengeluarkan l di mana pengguna telah membuat akun baru
void addNewUser(ListUser *l, char * username, char * password){
    User newUser;
    createUser(&newUser);
    UserAddress newNode = insertLastUser(l, newUser);
    snprintf(newNode->info.user_id, 7, "USER%03d", LENGTH(newNode));
    strcpy(newNode->info.username, username); // tungguin mesin kata
    strcpy(newNode->info.password, password); // tungguin mesin kata
}

// Mengecek apakah masukan Username dari pengguna ada di database
boolean isValidUsername(ListUser l, char * username){
    UserAddress Ltemp = &l;
    boolean found = false;
    while (Ltemp != NULL && !found){
        if (strcmp(Ltemp->info.username, username) == 0){ // tungguin mesin kata
            found = true;
        } else {
            Ltemp = NEXT(Ltemp);
        }
    }
    return found;
}

// Mengecek apakah input password dari user valid untuk akun tersebut
boolean isValidPassword(ListUser l, char * password, char * currentID){
    UserAddress Ltemp = &l;
    boolean found = false;
    while (Ltemp != NULL && !found){
        if (strcmp(Ltemp->info.password, password) == 0){ // tungguin mesin kata
            found = true;
        } else {
            Ltemp = NEXT(Ltemp);
        }
    }
    return found;
}

// Mengecek apakah Username yang akan diregister unik
boolean isUniqueUser(ListUser l, char * username){
    return !isValidUsername(l, username);
}