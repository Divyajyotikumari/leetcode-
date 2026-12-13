#include <stdlib.h>
#include <string.h>

char* gcdOfStrings(char* str1, char* str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    char* a = malloc(len1 + len2 + 1);
    char* b = malloc(len1 + len2 + 1);

    strcpy(a, str1);
    strcat(a, str2);

    strcpy(b, str2);
    strcat(b, str1);

    if (strcmp(a, b) != 0) {
        free(a);
        free(b);
        return "";
    }

    free(a);
    free(b);

    int x = len1, y = len2;

    while (y != 0) {
        int temp = y;
        y = x % y;
        x = temp;
    }

    char* result = malloc(x + 1);
    strncpy(result, str1, x);
    result[x] = '\0';

    return result;
}