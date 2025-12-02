#ifndef USERLIST_H
#define USERLIST_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "boolean.h"
#include "mesinkata.h"
#include "../utils/string.h"

/* Kamus Umum */
#define MAX_USERNAME_LENGTH 256
#define MAX_PASSWORD_LENGTH 21

/* Definisi struct user */
typedef struct {
    char userID[8]; /* formatnya 'USERXXX\0', bisa diubah jadi integer XXX */
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int karma;
    time_t created_at;
} User;

/* Definisi struct user-list */;
typedef struct node* UserAddress;
typedef struct node
{
    User info; /* User pada node saat ini */
    UserAddress next; /* List user pada node selanjutnya */
    int ID;
} ListUser;

#define USERID(u) (u).user_id
#define USERNAME(u) (u).username
#define PASSWORD(u) (u).password
#define KARMA(u) (u).karma
#define DATE(u) (u).created_at

#define UL_INFO(l) (l)->info
#define UL_NEXT(l) (l)->next
#define UL_ID(l) (l)->ID

extern char loginID[8];

/* ------------ LINKED LIST ------------ */
// I.S. Linked list sembarang
// F.S. Terbentuk Linked List kosong
void createLinkedList (ListUser *L);

// Membuat sebuah node baru bernilai val
UserAddress newUserNode(User val);

/*Menghasilkan true jika L kosong dan false jika tidak kosong*/
boolean isUserListEmpty (UserAddress L);

UserAddress insertLastUser(ListUser *L, User val);

/* ------------ USER ADT ------------*/
// I.S. user dengan data sembarang 
// F.S. user dengan data kosong   
void createUser(User *user);

// I.S. l harus terdefinisi, dan username unik
// F.S. Mengeluarkan l di mana pengguna telah membuat akun baru
void addNewUser(ListUser *l, Word username, Word password);

// Mengecek apakah masukan Username dari pengguna ada di database
// Jika terdapat username yang sesuai, mengembalikan true dan userID dari user tersebut melalui parameter userID
boolean isValidUsername(ListUser l, Word username, char *userID);

// Mengecek apakah input password dari user valid untuk akun tersebut
boolean isValidPassword(ListUser l, Word password, char *userID);

// Mengecek apakah Username yang akan diregister unik
boolean isUniqueUser(ListUser l, Word username);

// Mengecek apakah user sudah login
boolean isUserLoggedIn();

User getUserByID(ListUser l, char* userID);

void printUserList(UserAddress L);
#endif