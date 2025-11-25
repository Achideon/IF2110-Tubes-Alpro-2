#include "subgrodditList.h"


static void CopyCString(char *dest, char *src, int maxLen) {
    int i = 0;
    while (src[i] != '\0' && i < maxLen - 1) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}


void createSubGrodditList(SubGrodditList *list) {
    list->head = NULL;
    list->length = 0;
}

void generateSubGrodditId(SubGrodditList *list, char *output) {
    int index = list->length + 1;
    int hundreds, tens, ones;

    if (index < 0) {
        index = 0;
    }

    hundreds = (index / 100) % 10;
    tens     = (index / 10) % 10;
    ones     = index % 10;

    output[0] = 'S';
    output[1] = (char)('0' + hundreds);
    output[2] = (char)('0' + tens);
    output[3] = (char)('0' + ones);
    output[4] = '\0';
}

boolean isSubGrodditNameUnique(SubGrodditList list, Word name) {
    SubGrodditAddress p = list.head;

    while (p != NULL) {
        if (IsSameWord(name, p->data.name)) {
            return false;
        }
        p = p->next;
    }

    return true;
}

void addSubGrodditToLast(SubGrodditList *list, Word name) {
    if (!IsValidSubGrodditName(name)) {
        return;
    }

    if (!isSubGrodditNameUnique(*list, name)) {
        return;
    }

    SubGrodditAddress new_node = (SubGrodditAddress) malloc(sizeof(SubGrodditNode));
    if (new_node == NULL) {
        return;  
    }

    char idBuf[MAX_SUBGRODDIT_ID_LEN];
    generateSubGrodditId(list, idBuf);

    CreateSubGrodditFromWord(&new_node->data, idBuf, name);
    new_node->next = NULL;

    if (list->head == NULL) {
        list->head = new_node;
    } else {
        SubGrodditAddress p = list->head;
        while (p->next != NULL) {
            p = p->next;
        }
        p->next = new_node;
    }

    list->length++;
}


SubGrodditAddress findSubGrodditByName(SubGrodditList list, Word name) {
    SubGrodditAddress p = list.head;

    while (p != NULL) {
        if (IsSameWord(name, p->data.name)) {
            return p;
        }
        p = p->next;
    }

    return NULL;
}
