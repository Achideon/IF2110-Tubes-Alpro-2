#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "subgrodditManager.h"
#include "../main.h"
#include "../adt/subgrodditlist.h"
#include "../adt/subgroddit.h"
#include "../adt/postlist.h"
#include "../adt/post.h"
#include "../adt/user.h"
#include "../utils/string.h"

void createSubgroddit() {
    // validasi apakah sudah login
    if (!isUserLoggedIn()) {
        printf("Gagal membuat subgroddit. Silakan login terlebih dahulu.\n");
        while(!EndWord) ADVWORD();
        return;
    }

    printf("Masukkan nama subgroddit: ");
    ADVWORD();

    // validasi spasi
    if (!EndWord) {
        printf("Nama subgroddit tidak boleh mengandung spasi.\n");
        return;
    }

    Word name = currentWord;

    // validasi nama subgroddit
    if (!IsValidSubGrodditName(name)) {
        printf("Nama subgroddit tidak valid.\n");
        printf("Nama harus diawali dengan \"r/\" dan panjang minimal 3 karakter.\n");
        return;
    }

    // validasi nama sudah ada apa belum
    if (!isSubGrodditNameUnique(*subgroddits, name)) {
        char nameStr[NMax];
        WordToString(name, nameStr);
        printf("Subgroddit %s sudah ada! Gunakan nama lain.\n", nameStr);
        return;
    }

    // add subgroddit ke list
    addSubGroddit(subgroddits, name);

    char nameStr[NMax];
    WordToString(name, nameStr);
    printf("Subgroddit %s berhasil dibuat!\n", nameStr);

}

    static int comparePost(PostAddress a,PostAddress b, int isHotOrNew, int isIncrOrDecr) {
        // isHotOrNew hot jika != 0
        // isIncrOrDecr naik jika !+ 0
        if (isHotOrNew) {
            int va = PL_INFO(a).upvotes;
            int vb = PL_INFO(b).upvotes;

            if (isIncrOrDecr) {
                return va - vb;      
            } else {
                return vb - va;      
            }
        } 
        else {
            time_t ta = PL_INFO(a).created_at;
            time_t tb = PL_INFO(b).created_at;

            if (isIncrOrDecr) {
                if (ta < tb) {
                    return -1;
                }
                else if (ta > tb) {
                    return 1;
                }
                else {
                    return 0;
                }

            } 
            else {
                if (ta > tb) {
                    return -1;
                }
                else if (ta < tb) {
                    return 1;
                }
                else {
                    return 0;
                }

            }
        }
    }

void viewSubgroddit() {
    if (!isUserLoggedIn()) {
        printf("Tidak bisa melihat Subgroddit. Silakan login terlebih dahulu.\n");
        while(!EndWord) ADVWORD();
        return;
    }

    // validasi kekosongan subgroddit
    if (subgroddits == NULL || subgroddits->head == NULL) {
        printf("Belum ada subgroddit yang terdaftar.\n");
        return;
    }


    // validasi <NAME> <MODE> <ORDER> dari input command/
    ADVWORD();
    if (EndWord) {
        printf("Command yang valid: VIEW_SUBGRODDIT <NAME> <MODE> <ORDER>\n");
        printf("<NAMA>  : Nama subgroddit yang ingin dicari\n");
        printf("<MODE>  : Urutkan berdasarkan 'HOT' atau 'NEW'\n");
        printf("<ORDER> : Mode pengurutan, yaitu 'INCR' atau 'DECR'\n");
        return;
    }   
    Word name = currentWord;
    
    ADVWORD();
    if (EndWord) {
        printf("Format command salah.\n");
        printf("Command yang valid: VIEW_SUBGRODDIT <NAME> <MODE> <ORDER>\n");
        printf("<NAMA>  : Nama subgroddit yang ingin dicari\n");
        printf("<MODE>  : Urutkan berdasarkan 'HOT' atau 'NEW'\n");
        printf("<ORDER> : Mode pengurutan, yaitu 'INCR' atau 'DECR'\n");
        return;
    }
    Word modeW = currentWord;

    ADVWORD();
    Word orderW = currentWord;

    char nameStr[NMax];
    char modeStr[NMax];
    char orderStr[NMax];

    WordToString(name, nameStr);
    WordToString(modeW, modeStr);
    WordToString(orderW, orderStr);

    // cari subgroddit berdasar name
    SubGrodditAddress node = findSubGrodditByName(*subgroddits, name);
    if (node == NULL) {
        printf("Subgroddit %s tidak ditemukan.\n", nameStr);
        return;
    }

    // validasi mode
    int isHotOrNew;
    if (isStringSame(modeStr, "HOT")) {
        isHotOrNew = 1;
    } else if (isStringSame(modeStr, "NEW")) {
        isHotOrNew = 0;
    } else {
        printf("Mode tidak valid. Gunakan 'HOT' atau 'NEW'.\n");
        return;
    }

    // validasi order
    int isIncrorDecr;
    if (isStringSame(orderStr, "INCR")) {
        isIncrorDecr = 1;
    } else if (isStringSame(orderStr, "DECR")) {
        isIncrorDecr = 0;
    } else {
        printf("ORDER tidak valid. Gunakan 'INCR' atau 'DECR    '.\n");
        return;
    }

    // validasi kekosongan post
    if (posts == NULL) {
        printf("Belum ada post pada subgroddit %s.\n", nameStr);
        return;
    }

    char *targetSubId = SL_INFO(node).id;

    // hitung jumlah post dalam subgroddit
    int count = 0;
    PostAddress p = posts;
    while (p != NULL) {
        if (isStringSame(PL_INFO(p).sub_id, targetSubId)) {
            count++;
        }
        p = PL_NEXT(p);
    }

    if (count == 0) {
        printf("Belum ada post pada subgroddit %s.\n", nameStr);
        return;
    }

    // Alokasi array pointer untuk sort
    PostAddress *arr = (PostAddress *) malloc(sizeof(PostAddress) * count);
    if (arr == NULL) {
        return;
    }

    p = posts;
    int idx = 0;
    while (p != NULL) {
        if (isStringSame(PL_INFO(p).sub_id, targetSubId)) {
            arr[idx++] = p;
        }
        p = PL_NEXT(p);
    }

    // sorting post
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (comparePost(arr[i], arr[j], isHotOrNew, isIncrorDecr) > 0) {
                PostAddress tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
            }
        }
    }

    // display
    printf("══════════════════════════════════════════════\n");
    printf("Subgroddit : %s\n", nameStr);
    printf("Mode       : %s\n", modeStr);
    printf("Order      : %s\n", orderStr);
    printf("Jumlah post: %d\n", count);
    printf("══════════════════════════════════════════════\n");

for (int i = 0; i < count; i++) {
    Post *post = &PL_INFO(arr[i]);

    // Ambil user author
    User author = getUserByID(post->author_id);

    printf("[%s] (↑ %d | ↓ %d)\n", post->id, post->upvotes, post->downvotes);
    printf("Judul   : %s\n", post->title);
    printf("Author  : %s\n", author.username);
    printf("Tanggal : %s", ctime(&post->created_at));  
    printf("----------------------------------------------\n");
}


    free(arr);
}
