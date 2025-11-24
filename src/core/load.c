#include <stdio.h>
#include "../adt/mesinkata.h"
#include "load.h"

void loadData(){
    printf("Masukkan nama folder penyimpanan: ");
    STARTWORD();
    char folder_dict[NMax];
    WordToString(currentWord, folder_dict);

    
}   

int main(){
    loadData();
    return 0;
}