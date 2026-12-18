
#include <stdlib.h>
#include <string.h>

char* decodeString(char* s) {
    int n = strlen(s);

    char* result = (char*)malloc(100001 * sizeof(char));
    int* countStack = (int*)malloc(n * sizeof(int));
    char** stringStack = (char**)malloc(n * sizeof(char*));

    result[0] = '\0';  // Important initialization

    int top = -1;
    int num = 0;

    for (int i = 0; i < n; i++) {

        if (s[i] >= '0' && s[i] <= '9') {
            num = num * 10 + (s[i] - '0');
        }

        else if (s[i] == '[') {
            top++;

            countStack[top] = num;

            stringStack[top] = (char*)malloc(100001);
            strcpy(stringStack[top], result);

            result[0] = '\0';
            num = 0;
        }

        else if (s[i] == ']') {
            int repeat = countStack[top];
            char* previous = stringStack[top];

            int prevLen = strlen(previous);
            int currLen = strlen(result);

            char* temp = (char*)malloc(100001);

            strcpy(temp, previous);

            int pos = prevLen;

            for (int j = 0; j < repeat; j++) {
                memcpy(temp + pos, result, currLen);
                pos += currLen;
            }

            temp[pos] = '\0';

            strcpy(result, temp);

            free(previous);
            free(temp);

            top--;
        }

        else {
            int l = strlen(result);
            result[l] = s[i];
            result[l + 1] = '\0';
        }
    }

    free(countStack);
    free(stringStack);

    return result;
}
