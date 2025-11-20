#include "subgroddit.h"


void createSubGrodditList(SubGrodditList *list) {
    list->head = NULL;
    list->length = 0;
}

void generateSubGrodditId(SubGrodditList *list, char *output) {
    sprintf(output, "S%03d", list->length + 1);
}

boolean isSubGrodditNameUnique(SubGrodditList list, char *name) {
    SubGrodditAddress p = list.head;

    while (p != NULL) {
        if (strcmp(p->data.name, name) == 0) {
            return false;  
        }
        p = p->next;
    }

    return true;  
}

void addSubGroddit(SubGrodditList *list, char *name) {
    if (!isSubGrodditNameUnique(*list, name)) {
        printf("SubGroddit with name '%s' already exists!\n", name);
        return;
    }

    SubGrodditAddress new_node = (SubGrodditAddress)malloc(sizeof(SubGrodditNode));
    if (new_node == NULL) {
        return;
    }

    generateSubGrodditId(list, new_node->data.id);
    strcpy(new_node->data.name, name);  

    new_node->next = list->head;  
    list->head = new_node;        
    list->length++;               
}

SubGrodditAddress findSubGrodditByName(SubGrodditList list, char *name) {
    SubGrodditAddress p = list.head;

    while (p != NULL) {
        if (strcmp(p->data.name, name) == 0) {
            return p;  
        }
        p = p->next;
    }

    return NULL;  
}
