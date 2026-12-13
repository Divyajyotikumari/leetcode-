#include <string.h>
#include <stdlib.h>

char* reverseWords(char* s) {
    int n = strlen(s);
    char *result = (char*)malloc(n + 1);
    int i = n - 1;
    int k = 0;

    while (i >= 0) {
        while (i >= 0 && s[i] == ' ')
            i--;

        if (i < 0)
            break;

        int end = i;

        while (i >= 0 && s[i] != ' ')
            i--;

        int start = i + 1;

        if (k > 0)
            result[k++] = ' ';

        for (int j = start; j <= end; j++)
            result[k++] = s[j];
    }

    result[k] = '\0';
    return result;
}