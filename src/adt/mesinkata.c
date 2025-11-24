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
    boolean inQuote = false;
    if (currentChar == '"') {
        inQuote = true;
        ADV();  // lewati tanda kutip pertama
    }

    currentWord.Length = 0;
    while (currentChar != MARK) {
        if (inQuote) {
            /* MODE DI DALAM KUTIP */
            if (currentChar == '"') {
                ADV(); // lewati kutip penutup
                break;
            }
        } else {
            /* MODE NORMAL */
            if (currentChar == BLANK) {
                break;
            }
        }

        if (currentWord.Length < NMax) {
            currentWord.TabWord[currentWord.Length++] = currentChar;
        }

        ADV();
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

boolean IsAllDigit(Word W) {
    if (W.Length == 0) return false;
    for (int i = 0; i < W.Length; i++) {
        if (W.TabWord[i] < '0' || W.TabWord[i] > '9') return false;
    }
    return true;
}

int WordToInt(Word W, boolean *valid) {
    int result = 0;
    *valid = IsAllDigit(W);
    if (!(*valid)) return 0;

    for (int i = 0; i < W.Length; i++) {
        result = result * 10 + (W.TabWord[i] - '0');
    }
    return result;
}

void WordToString(Word W, char *s) {
    for (int i = 0; i < W.Length; i++) {
        s[i] = W.TabWord[i];
    }
    s[W.Length] = '\0';
}

void PrintWord(Word W) {
    for (int i = 0; i < W.Length; i++) {
        putchar(W.TabWord[i]);
    }
}
