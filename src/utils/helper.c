#include "helper.h"
#include <sys/stat.h>

int isDirectoryExist(const char *path) {
    struct stat st;
    if (stat(path, &st) == 0) {
        return S_ISDIR(st.st_mode); 
    }
    return 0; 
}