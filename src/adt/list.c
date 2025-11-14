// /* File : listlinier.h */
// /* contoh ADT list berkait dengan representasi fisik pointer  */
// /* Representasi address dengan pointer */
// /* ElType adalah integer */

// #ifndef listlinier_H
// #define listlinier_H

#include "boolean.h"
#include "list.h"
#include <stdio.h>
#include <stdlib.h>
// /* Definisi Node : */
// typedef int ElType;
// typedef struct node* Address;
// typedef struct node {
//     ElType info;
//     Address next;
// } Node;

// #define INFO(p) (p)->info
// #define NEXT(p) (p)->next

Address newNode(ElType val){
    Address p = (Address) malloc(sizeof(Node));
    if (p != NULL) {
        INFO(p) = val;
        NEXT(p) = NULL;
    }
    return p;
}

// /* Definisi List : */
// /* List kosong : FIRST(l) = NULL */
// /* Setiap elemen dengan Address p dapat diacu INFO(p), NEXT(p) */
// /* Elemen terakhir list: jika addressnya Last, maka NEXT(Last)=NULL */

// typedef Address List;

// #define IDX_UNDEF (-1)
// #define FIRST(l) (l)


/* PROTOTYPE */
/****************** PEMBUATAN LIST KOSONG ******************/
void CreateList(List *l){
    *l = NULL;
}
/* I.S. sembarang             */
/* F.S. Terbentuk list kosong */

/****************** TEST LIST KOSONG ******************/
boolean isEmpty(List l){
    return l == NULL;
}
/* Mengirim true jika list kosong */

/****************** GETTER SETTER ******************/
ElType getElmt(List l, int idx){
    Address p = l;
    int i = 0;
    while (i < idx && p != NULL) {
        p = NEXT(p);
        i++;
    }
    return INFO(p);
}
/* I.S. l terdefinisi, idx indeks yang valid dalam l, yaitu 0..length(l) */
/* F.S. Mengembalikan nilai elemen l pada indeks idx */

void setElmt(List *l, int idx, ElType val){
    Address p = *l;
    int i = 0;
    while (p != NULL && i < idx) {
        p = NEXT(p);
        i++;
    }
    if (p != NULL) {
        INFO(p) = val;
    }
}
/* I.S. l terdefinisi, idx indeks yang valid dalam l, yaitu 0..length(l) */
/* F.S. Mengubah elemen l pada indeks ke-idx menjadi val */

int indexOf(List l, ElType val){
    Address p = l;
    int idx = 0;
    while (p != NULL) {
        if (INFO(p) == val) {
            return idx;
        }
        p = NEXT(p);
        idx++;
    }
    return IDX_UNDEF;
}
/* I.S. l, val terdefinisi */
/* F.S. Mencari apakah ada elemen list l yang bernilai val */
/* Jika ada, mengembalikan indeks elemen pertama l yang bernilai val */
/* Mengembalikan IDX_UNDEF jika tidak ditemukan */

/****************** PRIMITIF BERDASARKAN NILAI ******************/
/*** PENAMBAHAN ELEMEN ***/
void insertFirst(List *l, ElType val){
    Address new = newNode(val);
    if (new != NULL) {
        NEXT(new) = *l;
        *l = new;
    }
}
/* I.S. l mungkin kosong */
/* F.S. Melakukan alokasi sebuah elemen dan */
/* menambahkan elemen pertama dengan nilai val jika alokasi berhasil. */
/* Jika alokasi gagal: I.S.= F.S. */

void insertLast(List *l, ElType val){
    Address new = newNode(val);
    if (new != NULL) {
        if (isEmpty(*l)) {
            *l = new;
        } else {
            Address p = *l;
            while (NEXT(p) != NULL) {
                p = NEXT(p);
            }
            NEXT(p) = new;
        }
    }
}
/* I.S. l mungkin kosong */
/* F.S. Melakukan alokasi sebuah elemen dan */
/* menambahkan elemen list di akhir: elemen terakhir yang baru */
/* bernilai val jika alokasi berhasil. Jika alokasi gagal: I.S.= F.S. */

void insertAt(List *l, ElType val, int idx){
    if (idx == 0) {
        insertFirst(l, val);
    } else if (idx > 0 && idx <= length(*l)) {
        Address p = *l;
        int i = 0;
        while (p != NULL && i < idx - 1) {
            p = NEXT(p);
            i++;
        }
        if (p != NULL) {
            Address new = newNode(val);
            if (new != NULL) {
                NEXT(new) = NEXT(p);
                NEXT(p) = new;
            }
        }
    }
}

/* I.S. l tidak mungkin kosong, idx indeks yang valid dalam l, yaitu 0..length(l) */
/* F.S. Melakukan alokasi sebuah elemen dan */
/* menyisipkan elemen dalam list pada indeks ke-idx (bukan menimpa elemen di i) */
/* yang bernilai val jika alokasi berhasil. Jika alokasi gagal: I.S.= F.S. */

/*** PENGHAPUSAN ELEMEN ***/
void deleteFirst(List *l, ElType *val){
    if (*l != NULL) {
        Address del = *l;
        *val = INFO(del);
        *l = NEXT(del);
        free(del);
    }
}
/* I.S. List l tidak kosong  */
/* F.S. Elemen pertama list dihapus: nilai info disimpan pada x */
/*      dan alamat elemen pertama di-dealokasi */
void deleteLast(List *l, ElType *val){
    if (*l != NULL) {
        if (NEXT(*l) == NULL) {
            *val = INFO(*l);
            free(*l);
            *l = NULL;
        } else {
            Address prev = NULL;
            Address curr = *l;
            while (NEXT(curr) != NULL) {
                prev = curr;
                curr = NEXT(curr);
            }
            *val = INFO(curr);
            NEXT(prev) = NULL;
            free(curr);
        }
    }
}
/* I.S. list tidak kosong */
/* F.S. Elemen terakhir list dihapus: nilai info disimpan pada x */
/*      dan alamat elemen terakhir di-dealokasi */

void deleteAt(List *l, int idx, ElType *val){
    if (idx == 0) {
        deleteFirst(l, val);
    } else if (idx > 0 && idx < length(*l)) {
        Address prev = *l;
        for (int i = 0; i < idx - 1; i++) {
            prev = NEXT(prev);
        }
        Address del = NEXT(prev);
        *val = INFO(del);
        NEXT(prev) = NEXT(del);
        free(del);
    }
}
/* I.S. list tidak kosong, idx indeks yang valid dalam l, yaitu 0..length(l) */
/* F.S. val diset dengan elemen l pada indeks ke-idx. */
/*      Elemen l pada indeks ke-idx dihapus dari l */


/****************** PROSES SEMUA ELEMEN LIST ******************/
void displayList(List l){
    printf("[");
    Address p = l;
    while (p != NULL) {
        printf("%d", INFO(p));
        if (NEXT(p) != NULL) printf(",");
        p = NEXT(p);
    }
    printf("]\n");
}
// void printInfo(List l);
/* I.S. List mungkin kosong */
/* F.S. Jika list tidak kosong, iai list dicetak ke kanan: [e1,e2,...,en] */
/* Contoh : jika ada tiga elemen bernilai 1, 20, 30 akan dicetak: [1,20,30] */
/* Jika list kosong : menulis [] */
/* Tidak ada tambahan karakter apa pun di awal, akhir, atau di tengah */

int length(List l){
    int count = 0;
    Address p = l;
    while (p != NULL) {
        count++;
        p = NEXT(p);
    }
    return count;
}
/* Mengirimkan banyaknya elemen list; mengirimkan 0 jika list kosong */

/****************** PROSES TERHADAP LIST ******************/
List concat(List l1, List l2) {
    List l3 = NULL, tail = NULL;
    Address p = l1;
    while (p != NULL) {
        Address new = newNode(INFO(p));
        if (new == NULL) return l3;
        if (l3 == NULL) {
            l3 = new;
            tail = new;
        } else {
            NEXT(tail) = new;
            tail = new;
        }
        p = NEXT(p);
    }
    p = l2;
    while (p != NULL) {
        Address new = newNode(INFO(p));
        if (new == NULL) return l3;
        if (l3 == NULL) {
            l3 = new;
            tail = new;
        } else {
            NEXT(tail) = new;
            tail = new;
        }
        p = NEXT(p);
    }
    return l3;
}
/* I.S. l1 dan l2 sembarang */
/* F.S. l1 dan l2 kosong, l3 adalah hasil konkatenasi l1 & l2 */
/* Konkatenasi dua buah list : l1 dan l2    */
/* menghasilkan l3 yang baru (dengan elemen list l1 dan l2 secara beurutan). */
/* Tidak ada alokasi/dealokasi pada prosedur ini */
