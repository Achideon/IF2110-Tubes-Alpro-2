#include "subgroddit.h"

static void CopyCString(char *dest, char *src, int maxLen) {
    int i = 0;
    while (src[i] != '\0' && i < maxLen - 1) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}


void CreateSubGroddit(SubGroddit *sg,char *sub_id,char *name) {
    CopyCString(sg->id, sub_id, MAX_SUBGRODDIT_ID_LEN);
    CopyCString(sg->name, name, MAX_SUBGRODDIT_NAME_LEN);
}

void CreateSubGrodditFromWord(SubGroddit *sg,char *sub_id,Word nameWord) {
    int i;
    int limit;

    CopyCString(sg->id, sub_id, MAX_SUBGRODDIT_ID_LEN);

    limit = nameWord.Length;
    if (limit > MAX_SUBGRODDIT_NAME_LEN - 1) {
        limit = MAX_SUBGRODDIT_NAME_LEN - 1;
    }

    for (i = 0; i < limit; i++) {
        sg->name[i] = nameWord.TabWord[i];
    }
    sg->name[limit] = '\0';
}

boolean IsValidSubGrodditName(Word nameWord) {
    if (nameWord.Length < 3) {
        return false;
    }
    if (nameWord.TabWord[0] != 'r') {
        return false;
    }
    if (nameWord.TabWord[1] != '/') {
        return false;
    }

    return true;
}

void PrintSubGroddit(SubGroddit sg) {
    printf("SubGroddit ID   : %s\n", sg.id);
    printf("SubGroddit Name : %s\n", sg.name);
}
