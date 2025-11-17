#include <stdio.h>
#include "mesinkata.h"

boolean EndWord;
Word currentWord;

const char *banned_words[] = {
    // TODO : Kata_kasar_i diubah sesuai kebutuhan
    "kata_kasar_1",
    "kata_kasar_2",
    "kata_kasar_3",
    // ...
    NULL 
};

void IgnoreBlanks()
{
    /* Mengabaikan satu atau beberapa BLANK
       I.S. : currentChar sembarang
       F.S. : currentChar ≠ BLANK atau currentChar = MARK */
    while (currentChar == BLANK)
    {
        ADV();
    }
}

void STARTWORD()
{
    /* I.S. : currentChar sembarang
       F.S. : EndWord = true, dan currentChar = MARK;
              atau EndWord = false, currentWord adalah kata yang sudah diakuisisi,
              currentChar karakter pertama sesudah karakter terakhir kata */
    START();
    IgnoreBlanks();
    if (currentChar == MARK)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        CopyWord();
    }
}

void ADVWORD()
{
    /* I.S. : currentChar adalah karakter pertama kata yang akan diakuisisi
       F.S. : currentWord adalah kata terakhir yang sudah diakuisisi,
              currentChar adalah karakter pertama dari kata berikutnya, mungkin MARK
              Jika currentChar = MARK, EndWord = true.
       Proses : Akuisisi kata menggunakan procedure CopyWord */
    IgnoreBlanks();
    if (currentChar == MARK)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        CopyWord();
        IgnoreBlanks();
    }
}

void CopyWord()
{
    /* Mengakuisisi kata, menyimpan dalam currentWord
       I.S. : currentChar adalah karakter pertama dari kata
       F.S. : currentWord berisi kata yang sudah diakuisisi;
              currentChar = BLANK atau currentChar = MARK;
              currentChar adalah karakter sesudah karakter terakhir yang diakuisisi.
              Jika panjang kata melebihi CAPACITY, maka sisa kata terpotong */
    currentWord.Length = 0;
    while (currentChar != BLANK && currentChar != MARK)
    {
        if (currentWord.Length < NMax)
        { // jika lebih akan terpotong
            currentWord.TabWord[currentWord.Length++] = currentChar;
            ADV();
        }
        else
            break;
    }
}

boolean IsSameWord(Word K1, char *str) {
    int i = 0;
    while (str[i] != '\0' && i < K1.Length) {
        if (K1.TabWord[i] != str[i]) {
            return false;
        }
        i++;
    }
    return (i == K1.Length && str[i] == '\0');
}

char** IsToxic(Word K1) {
    const char **ptr = banned_words;
    boolean found = false;
    char** result = NULL;
    while (*ptr != NULL) {
        if (IsSameWord(K1, *ptr)) {
            found = true;
            result = (char**)ptr;
        }
        ptr++;
    }
    return found ? result : NULL;
}