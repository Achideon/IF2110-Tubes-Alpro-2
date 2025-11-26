#include <stdio.h>
#include <stdlib.h>
#include "linkedlist.h"

/* Alokasi node baru */
Address newNode(ElType val)
{
    Address p = (Address)malloc(sizeof(Node));
    if (p != NULL)
    {
        INFO(p) = val;
        NEXT(p) = NULL;
    }
    return p;
}

/* Membuat list kosong */
void CreateList(List *l)
{
    *l = NULL;
}

/* Mengecek apakah list kosong */
boolean isEmpty(List l)
{
    return l == NULL;
}

/* Mengambil elemen pada indeks tertentu */
ElType getElmt(List l, int idx)
{
    int i = 0;
    Address p = l;
    while (i < idx && p != NULL)
    {
        p = NEXT(p);
        i++;
    }
    return INFO(p);
}

/* Menetapkan nilai elemen pada indeks tertentu */
void setElmt(List *l, int idx, ElType val)
{
    int i = 0;
    Address p = *l;
    while (i < idx && p != NULL)
    {
        p = NEXT(p);
        i++;
    }
    if (p != NULL)
    {
        INFO(p) = val;
    }
}

/* Mencari indeks pertama dari elemen bernilai val */
int indexOf(List l, ElType val)
{
    int idx = 0;
    Address p = l;
    while (p != NULL)
    {
        if (INFO(p) == val)
            return idx;
        p = NEXT(p);
        idx++;
    }
    return IDX_UNDEF;
}

/* Menambahkan elemen di awal list */
void insertFirst(List *l, ElType val)
{
    Address p = newNode(val);
    if (p != NULL)
    {
        NEXT(p) = *l;
        *l = p;
    }
}

/* Menambahkan elemen di akhir list */
void insertLast(List *l, ElType val)
{
    Address p = newNode(val);
    if (p != NULL)
    {
        if (isEmpty(*l))
        {
            *l = p;
        }
        else
        {
            Address last = *l;
            while (NEXT(last) != NULL)
            {
                last = NEXT(last);
            }
            NEXT(last) = p;
        }
    }
}

/* Menyisipkan elemen pada indeks tertentu */
void insertAt(List *l, ElType val, int idx)
{
    if (idx == 0)
    {
        insertFirst(l, val);
    }
    else
    {
        Address p = newNode(val);
        if (p != NULL)
        {
            Address prev = *l;
            int i = 0;
            while (i < idx - 1 && NEXT(prev) != NULL)
            {
                prev = NEXT(prev);
                i++;
            }
            NEXT(p) = NEXT(prev);
            NEXT(prev) = p;
        }
    }
}

/* Menghapus elemen pertama */
void deleteFirst(List *l, ElType *val)
{
    Address p = *l;
    *val = INFO(p);
    *l = NEXT(p);
    free(p);
}

/* Menghapus elemen terakhir */
void deleteLast(List *l, ElType *val)
{
    Address p = *l;
    if (NEXT(p) == NULL)
    {
        *val = INFO(p);
        *l = NULL;
        free(p);
    }
    else
    {
        Address prev = NULL;
        while (NEXT(p) != NULL)
        {
            prev = p;
            p = NEXT(p);
        }
        *val = INFO(p);
        NEXT(prev) = NULL;
        free(p);
    }
}

/* Menghapus elemen di indeks tertentu */
void deleteAt(List *l, int idx, ElType *val)
{
    if (idx == 0)
    {
        deleteFirst(l, val);
    }
    else
    {
        Address prev = *l;
        int i = 0;
        while (i < idx - 1 && NEXT(prev) != NULL)
        {
            prev = NEXT(prev);
            i++;
        }
        Address p = NEXT(prev);
        *val = INFO(p);
        NEXT(prev) = NEXT(p);
        free(p);
    }
}

/* Menghitung panjang list */
int length(List l)
{
    int len = 0;
    Address p = l;
    while (p != NULL)
    {
        len++;
        p = NEXT(p);
    }
    return len;
}

/* Menggabungkan dua list */
List concat(List l1, List l2)
{
    List l3;
    CreateList(&l3);
    Address p = l1;
    while (p != NULL)
    {
        insertLast(&l3, INFO(p));
        p = NEXT(p);
    }
    p = l2;
    while (p != NULL)
    {
        insertLast(&l3, INFO(p));
        p = NEXT(p);
    }
    return l3;
}
