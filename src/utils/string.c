#include <stdio.h>
#include "../adt/boolean.h"
#include "string.h"

boolean isStringSame(char *string1, char *string2){
    if(stringLength(string1) != stringLength(string2)) return false;
    
    int len = stringLength(string1);
    for(int i = 0; i < len; i++){
        if(string1[i] != string2[i]) return false;
    } return true;
}

void copyString(char *destination, char *source){
    int i = 0;
    int len = stringLength(source);
    
    while(i < len){
        destination[i] = source[i];
        i++;
    } destination[i] = '\0';
}

int stringLength(char *string){
    int result = 0;
    while(string[result] != '\0'){
        result++;
    } return result;
}