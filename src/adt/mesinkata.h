/* File: mesinkata.h */
/* Definisi Mesin Word: Model Akuisisi Versi I */

#ifndef __MESINKATA_H__
#define __MESINKATA_H__

#include "boolean.h"
#include "mesinkarakter.h"

#define NMax 256
#define BLANK ' '

typedef struct
{
   char TabWord[NMax]; /* container penyimpan kata, indeks yang dipakai [0..NMax-1] */
   int Length;
} Word;

/* State Mesin Word */
extern boolean EndWord;
extern boolean EndWordFile;
extern Word currentWord;


void IgnoreBlanks();
/* Mengabaikan satu atau beberapa BLANK
I.S. : currentChar sembarang
F.S. : currentChar ≠ BLANK atau currentChar = MARK */

void STARTWORD();
/* I.S. : currentChar sembarang
F.S. : EndWord = true, dan currentChar = MARK;
atau EndWord = false, currentWord adalah kata yang sudah diakuisisi,
currentChar karakter pertama sesudah karakter terakhir kata */


void ADVWORD();
/* I.S. : currentChar adalah karakter pertama kata yang akan diakuisisi
   F.S. : currentWord adalah kata terakhir yang sudah diakuisisi,
          currentChar adalah karakter pertama dari kata berikutnya, mungkin MARK
          Jika currentChar = MARK, EndWord = true.
   Proses : Akuisisi kata menggunakan procedure SalinWord */

void CopyWord();
/* Mengakuisisi kata, menyimpan dalam currentWord
   I.S. : currentChar adalah karakter pertama dari kata
   F.S. : currentWord berisi kata yang sudah diakuisisi;
          currentChar = BLANK atau currentChar = MARK;
          currentChar adalah karakter sesudah karakter terakhir yang diakuisisi.
          Jika panjang kata melebihi NMax, maka sisa kata "dipotong" */

boolean IsSameWord(Word K1, char *str);
/* Fungsi untuk membandingkan apakah sebuah Word sama dengan string tertentu
   Dua kata dikatakan sama jika panjang dan urutan karakternya identik
   I.S. K1 dan str terdefinisi
   F.S. Mengembalikan true jika K1 sama dengan str, false jika tidak

   Contoh:
   - K1 = "KOMA", str = "KOMA" -> return true
   - K1 = "TITIK", str = "KOMA" -> return false
   - K1 = "", str = "" -> return true */

boolean IsAllDigit(Word W);
/* true jika semua karakter di W.TabWord[0..Length-1] adalah '0'..'9' */

int WordToInt(Word W, boolean *valid);
/* Mengubah Word jadi integer. *valid = false jika ada non-digit atau overflow sederhana. */

void WordToString(Word W, char *s);
/* Menyalin W ke s dan menambahkan '\0' di akhir. 
   Pastikan buffer s punya ukuran minimal W.Length + 1.
*/

// Mencetak Word ke layar
void PrintWord(Word w);

// Memulai pembacaan kata dari file
void STARTWORDFILE(char *filename);

// Mengabaikan satu atau beberapa delimiter dalam file
void IgnoreDelimiters();

// Mengakuisisi kata dari file, menyimpan dalam currentWord
void IgnoreDelimitersFile();

// Melanjutkan pembacaan kata dari file
void CopyWordFile();

// Melanjutkan pembacaan kata dari file
void ADVWORDFILE();
#endif
