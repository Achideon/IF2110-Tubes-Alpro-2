#include <stdio.h>
#include <stdlib.h>
#include "subgroddit.h"

#include "../adt/boolean.h"
#include "../adt/mesinkata.h"
#include "../adt/subgroddit.h"
#include "../adt/subgrodditList.h"

/* Global External Variables */
extern SubGrodditList *subgroddits;
extern char loginID[8];

void runCreateSubgroddit() {
    /* 1. Validasi Login */
    if (loginID[0] == '\0') {
        printf("Anda harus login terlebih dahulu untuk membuat subgroddit.\n");
        return;
    }

    /* 2. Input Nama */
    printf("Masukkan nama Subgroddit (diawali r/): \n>> ");
    STARTWORD();
    Word nameWord = currentWord;
    char subgroddit_name[256];
    WordToString(nameWord, subgroddit_name);

    /* 3. Validasi Input Menggunakan Fungsi ADT */
    if (nameWord.Length == 0) {
        printf("Gagal: Nama Subgroddit tidak boleh kosong.\n");
        return;
    }

    if (!IsValidSubGrodditName(nameWord)) {
        printf("Gagal: Nama Subgroddit harus diawali dengan 'r/' dan minimal 3 karakter.\n");
        return;
    }

    if (!isSubGrodditNameUnique(*subgroddits, nameWord)) {
        printf("Gagal: Subgroddit '%s' sudah ada.\n", subgroddit_name);
        return;
    }

    /* 4. add SubGroddit */
    addSubGroddit(subgroddits, nameWord);

    /* 5. Feedback Sukses */
    printf("Subgroddit '%s' berhasil dibuat!\n", subgroddit_name);
}