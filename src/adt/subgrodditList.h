#ifndef SUBGRODDITLIST_H
#define SUBGRODDITLIST_H

#include <stdio.h>
#include <stdlib.h>
#include "boolean.h"
#include "mesinkata.h"
#include "subgroddit.h"

typedef struct tSubGrodditNode *SubGrodditAddress;

typedef struct tSubGrodditNode {
    SubGroddit info;
    SubGrodditAddress next;
} SubGrodditNode;

typedef struct {
    SubGrodditAddress head;
    int length;
} SubGrodditList;

#define SL_INFO(P)   (P)->info
#define SL_NEXT(P)   (P)->next

// inisiasi list subGroddit 
void createSubGrodditList(SubGrodditList *list);

// validasi apakah list kosong
boolean IsSubGrodditListEmpty(SubGrodditAddress L);

// alokasi node baru berisi val
SubGrodditAddress NewSubGrodditNode(SubGroddit val);

// menambahkan val di akhir list L 
SubGrodditAddress InsertLastSubGroddit(SubGrodditAddress *L, SubGroddit val);

// menghasilkan id untuk SubGroddit baru berdasarkan length 
void generateSubGrodditId(SubGrodditList *list, char *output);

// menghasilkan true jika name masih belum ada di list 
boolean isSubGrodditNameUnique(SubGrodditList list, Word name);

// menambahkan subGroddit baru dengan nama name di akhir list
void addSubGroddit(SubGrodditList *list, Word name);

// mencari subGroddit yang memiliki name
SubGrodditAddress findSubGrodditByName(SubGrodditList list, Word name);

#endif
