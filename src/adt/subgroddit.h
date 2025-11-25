#ifndef SUBGRODDIT_H
#define SUBGRODDIT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boolean.h"

typedef struct {
    char id[12];
    char name[256];
} SubGroddit;

typedef struct tSubGrodditNode* SubGrodditAddress;

typedef struct tSubGrodditNode {
    SubGroddit data;
    SubGrodditAddress next;
} SubGrodditNode;

typedef struct {
    SubGrodditAddress head;
    int length;    
} SubGrodditList;


void createSubGrodditList(SubGrodditList *list);
//Inisiasi list subGroddit dan membuat list kosong dengan head = Null dan length = 0

void generateSubGrodditId(SubGrodditList *list, char *output);
//Menghasilkan id buat subGroddit baru berdasarkan length list

boolean isSubGrodditNameUnique(SubGrodditList list, char *name);
//Menghasilkan true jika name masih belum ada di list untuk setiap <SubGroddit>.name dan false jika sebaliknya

void addSubGroddit(SubGrodditList *list, char *name);
//Menambahkan subGroddit baru dengan nama <name> ke list <list>

SubGrodditAddress findSubGrodditByName(SubGrodditList list, char *name);
//Mencari subGroddit yang memiliki nama <name>
//jika ketemu, akan mengembalikan pointer ke subGroddit yang ditemukan, Null jika tidak

#endif
