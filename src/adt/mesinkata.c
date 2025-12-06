/* mesinkata.c - mesin kata untuk stdin dan file (CSV-friendly) */
#include <stdio.h>
#include "mesinkata.h"

boolean EndWord;
boolean EndWordFile;
Word currentWord;

/* ----- BAN LIST, utilitas lain tetap sama ----- */
const char *banned_words[] = {
    "kata_kasar_1",
    "kata_kasar_2",
    "kata_kasar_3",
    NULL
};

void IgnoreBlanks()
{
    while (currentChar == BLANK || currentChar == '\n') {
        ADV();
    }
}

void STARTWORD()
{
    START();    
    IgnoreBlanks();

    if (currentChar == MARK) {
        EndWord = true;
    } else {
        EndWord = false;
        CopyWord(); 
        IgnoreBlanks();
    }
}

void ADVWORD()
{
    IgnoreBlanks();

    if (currentChar == MARK) {
        EndWord = true;
    } else {
        EndWord = false;
        CopyWord();
    }
}

void CopyWord()
{   
    if (currentChar == '"' || currentChar == '\n') {
        ADV();
    }

    currentWord.Length = 0;
    while (currentChar != MARK && currentChar != BLANK) {
        if (currentChar == '"' || currentChar == '\n') {
            ADV();
            continue;
        }
        if (currentWord.Length < NMax) {
            currentWord.TabWord[currentWord.Length++] = currentChar;
        }
        ADV();
    }
    if (currentChar == MARK) {
        EndWord = true;
    }
    printf("\033[0m");
}

void STARTWORDFILE(char *filename)
{
    STARTFILE(filename);   
    IgnoreDelimitersFile();

    if (currentChar == MARKFILE) {
        EndWordFile = true;
    } else {
        EndWordFile = false;
        CopyWordFile();
    }
}

void ADVWORDFILE()
{
    IgnoreDelimitersFile();

    if (currentChar == MARKFILE) {
        EndWordFile = true; 
    } else {
        EndWordFile = false; 
        CopyWordFile();    
    }
}

void IgnoreDelimitersFile()
{
    while (currentChar == ' ' ||
           currentChar == ',' ||
           currentChar == '\n' ||
           currentChar == '\r' ||
           currentChar == '\t')
    {
        ADVFILE();
    }
}

void CopyWordFile()
{
    currentWord.Length = 0;
    boolean inQuotes = false;

    if (currentChar == '"') {
        inQuotes = true;
        ADVFILE();
    }

    while (currentChar != MARKFILE)
    {
        if (!inQuotes && (currentChar == ',' || currentChar == '\n' || currentChar == '\r')) {
            break;
        }

        if (currentChar == '"') {
            inQuotes = !inQuotes;
            ADVFILE();
            continue;
        }

        if (currentWord.Length < NMax) {
            currentWord.TabWord[currentWord.Length++] = currentChar;
        }

        ADVFILE();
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
        if (W.TabWord[i] == '-' && i == 0) continue;
        if (W.TabWord[i] < '0' || W.TabWord[i] > '9') return false;
    }
    return true;
}

int WordToInt(Word W, boolean *valid) {
    int result = 0;
    *valid = IsAllDigit(W);
    if (!(*valid)) return 0;

    int startIndex = (W.TabWord[0] == '-') ? 1 : 0;
    for (int i = startIndex; i < W.Length; i++) {
        result = result * 10 + (W.TabWord[i] - '0');
    }
    if (W.TabWord[0] == '-') {
        result = -result;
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
