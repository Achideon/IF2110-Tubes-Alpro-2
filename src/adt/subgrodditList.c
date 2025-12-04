#include "subgrodditList.h"

void createSubGrodditList(SubGrodditList *list) {
    list->head = NULL;
    list->length = 0;
}

boolean IsSubGrodditListEmpty(SubGrodditAddress L) {
    return (L == NULL);
}

SubGrodditAddress NewSubGrodditNode(SubGroddit val) {
    SubGrodditAddress P = (SubGrodditAddress) malloc(sizeof(SubGrodditNode));
    if (P != NULL) {
        SL_INFO(P) = val;
        SL_NEXT(P) = NULL;
    }
    return P;
}

SubGrodditAddress InsertLastSubGroddit(SubGrodditAddress *L, SubGroddit val) {
    SubGrodditAddress P = NewSubGrodditNode(val);
    if (P != NULL) {
        if (IsSubGrodditListEmpty(*L)) {
            *L = P;
        } else {
            SubGrodditAddress curr = *L;
            while (SL_NEXT(curr) != NULL) {
                curr = SL_NEXT(curr);
            }
            SL_NEXT(curr) = P;
        }
    }
    return P;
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
        if (IsSameWord(name, SL_INFO(p).name)) {
            return false;
        }
        p = SL_NEXT(p);
    }

    return true;
}

void addSubGroddit(SubGrodditList *list, Word name) {
    if (!IsValidSubGrodditName(name)) {
        return;
    }

    if (!isSubGrodditNameUnique(*list, name)) {
        return;
    }

    char idBuf[MAX_SUBGRODDIT_ID_LEN];
    generateSubGrodditId(list, idBuf);

    SubGroddit val;
    CreateSubGrodditFromWord(&val, idBuf, name);

    if (InsertLastSubGroddit(&(list->head), val) != NULL) {
        list->length++;
    }
}

SubGrodditAddress findSubGrodditByName(SubGrodditList list, Word name) {
    SubGrodditAddress p = list.head;

    while (p != NULL) {
        if (IsSameWord(name, SL_INFO(p).name)) {
            return p;
        }
        p = SL_NEXT(p);
    }

    return NULL;
}
