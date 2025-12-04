#ifndef SUBGRODDIT_H
#define SUBGRODDIT_H

#include <stdio.h>
#include "boolean.h"
#include "mesinkata.h"

#define MAX_SUBGRODDIT_NAME_LEN 256
#define MAX_SUBGRODDIT_ID_LEN 8

typedef struct {
    char id[MAX_SUBGRODDIT_ID_LEN];            
    char name[MAX_SUBGRODDIT_NAME_LEN];       
} SubGroddit;

// Membuat subGroddit .
void CreateSubGroddit(SubGroddit *sg,char *sub_id,char *name);

// sub_id: ID subgroddit 
// nameWord: nama subgroddit dalam bentuk word
void CreateSubGrodditFromWord(SubGroddit *sg,char *sub_id,Word nameWord);

// Mengecek apakah nama subgroddit valid:
// minimal panjang 3
// diawali 'r/'
boolean IsValidSubGrodditName(Word nameWord);

// Display subgroddit 
void PrintSubGroddit(SubGroddit sg);

#endif
