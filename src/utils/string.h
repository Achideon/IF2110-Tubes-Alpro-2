#ifndef STRING_H
#define STRING_H

#include <stdio.h>
#include "../adt/boolean.h"

// Mengembalikan true jika string1 == string2
boolean isStringSame(char *string1, char *string2);

// Menyalin isi string dari source ke destination
void copyString(char *destination, char *source);

// Mengembalikan panjang string
int stringLength(char *string);

#endif