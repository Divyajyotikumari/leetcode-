#include <stdlib.h>
#include <string.h>

char* longestCommonPrefix(char** strs, int strsSize) {
    if (strsSize == 0) {
        char* empty = (char*)malloc(1);
        empty[0] = '\0';
        return empty;
    }

    for (int i = 0; strs[0][i] != '\0'; i++) {
        char c = strs[0][i];
        for (int j = 1; j < strsSize; j++) {
            if (strs[j][i] != c) {
                char* res = (char*)malloc((size_t)i + 1);
                memcpy(res, strs[0], (size_t)i);
                res[i] = '\0';
                return res;
            }
        }
    }

    size_t len = strlen(strs[0]);
    char* res = (char*)malloc(len + 1);
    memcpy(res, strs[0], len + 1);
    return res;
}
