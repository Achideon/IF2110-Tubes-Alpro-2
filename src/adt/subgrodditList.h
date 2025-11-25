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

// Inisiasi list subGroddit dan membuat list kosong dengan head = NULL dan length = 0 
void createSubGrodditList(SubGrodditList *list);

// Menghasilkan ID untuk SubGroddit baru berdasarkan length list.
void generateSubGrodditId(SubGrodditList *list, char *output);

// Menghasilkan true jika name masih belum ada di list untuk setiap data.name pada list, false jika sudah ada. 
boolean isSubGrodditNameUnique(SubGrodditList list, Word name);

// Menambahkan subGroddit baru dengan nama name ke list list.

void addSubGrodditToLast(SubGrodditList *list, Word name);

// Mencari subGroddit yang memiliki nama name (word).
SubGrodditAddress findSubGrodditByName(SubGrodditList list, Word name);

#endif
