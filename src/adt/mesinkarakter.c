/* File: mesinkar.c */
/* Implementasi Mesin Karakter */

#include "mesinkarakter.h"
#include <stdio.h>

char currentChar;
boolean EOP;

static FILE *pita;
static FILE *pita2;
static int retval;

void START()
{
   /* Mesin siap dioperasikan. Pita disiapkan untuk dibaca.
      Karakter pertama yang ada pada pita posisinya adalah pada jendela.
      I.S. : sembarang
      F.S. : currentChar adalah karakter pertama pada pita. Jika currentChar != MARK maka EOP akan padam (false).
            Jika currentChar = MARK maka EOP akan menyala (true) */

   /* Algoritma */
   char currentChar;
   pita = stdin;
   ADV();
}

void ADV()
{
   /* Pita dimajukan satu karakter.
   I.S. : Karakter pada jendela =
   currentChar, currentChar != MARK
   F.S. : currentChar adalah karakter berikutnya dari currentChar yang lama,
   currentChar mungkin = MARK.
   Jika  currentChar = MARK maka EOP akan menyala (true) */
   
   /* Algoritma */
   retval = fscanf(pita, "%c", &currentChar);
   EOP = (currentChar == MARK);
   if (EOP)
   {
         fclose(pita);
   }
}

void STARTFILE(char *filename)
{
   EOP = false;
   pita2 = fopen(filename, "r");

   if (pita2 == NULL) {
      fprintf(stderr, "ERROR: Gagal membuka file data di path: %s\n", filename);
      currentChar = MARKFILE;
      EOP = true;
      fclose(pita2);
      return;
   }

   ADVFILE(); 
}

void ADVFILE()
{
   int c = fgetc(pita2);
   EOP = (currentChar == MARKFILE);
   if (c == MARKFILE) {
      printf("DEBUG: mencapai EOF pada file: %d\n", c);
      currentChar = MARKFILE;  
      EOP = true;
      fclose(pita2);
      return;
   }

   currentChar = (char)c;
}