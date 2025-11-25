#ifndef SUBGRODDITLIST_H
#define SUBGRODDITLIST_H

#include <stdio.h>
#include <stdlib.h>
#include "boolean.h"
#include "mesinkata.h"
#include "subgroddit.h"

typedef struct tSubGrodditNode *SubGrodditAddress;

typedef struct tSubGrodditNode {
    SubGroddit data;
    SubGrodditAddress next;
} SubGrodditNode;

typedef struct {
    SubGrodditAddress head;
    int length;
} SubGrodditList;

// inisiasi list subGroddit 
void createSubGrodditList(SubGrodditList *list);

// validasi apakah list kosong
boolean IsSubGrodditListEmpty(SubGrodditAddress L);

// alokasi node baru berisi val
SubGrodditAddress NewSubGrodditNode(SubGroddit name);

// Menambahkan val di akhir list L 
SubGrodditAddress InsertLastSubGroddit(SubGrodditAddress *L, SubGroddit name);

// Menghasilkan id untuk SubGroddit baru berdasarkan length 
void generateSubGrodditId(SubGrodditList *list, char *output);

// Menghasilkan true jika name masih belum ada di list untuk setiap data.name pada list, false jika sudah ada
boolean isSubGrodditNameUnique(SubGrodditList list, Word name);

// Menambahkan subGroddit baru dengan nama name ke list (disisipkan di akhir list)
void addSubGroddit(SubGrodditList *list, Word name);

// Mencari subGroddit yang memiliki nama name word. Mengembalikan address node jika ketemu, NULL jika tidak
SubGrodditAddress findSubGrodditByName(SubGrodditList list, Word name);

#endif
