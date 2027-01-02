#include <stdlib.h>
#include <string.h>

char* simplifyPath(char* path) {
    int n = strlen(path);

    char **stack = (char **)malloc(n * sizeof(char *));
    int top = 0;

    char *token = strtok(path, "/");

    while (token != NULL) {

        if (strcmp(token, ".") == 0) {
            // Do nothing
        }
        else if (strcmp(token, "..") == 0) {
            if (top > 0) {
                top--;
            }
        }
        else {
            stack[top++] = token;
        }

        token = strtok(NULL, "/");
    }

    // Maximum result length is n + 1
    char *result = (char *)malloc((n + 1) * sizeof(char));
    int pos = 0;

    if (top == 0) {
        result[0] = '/';
        result[1] = '\0';

        free(stack);
        return result;
    }

    for (int i = 0; i < top; i++) {
        result[pos++] = '/';

        int len = strlen(stack[i]);

        for (int j = 0; j < len; j++) {
            result[pos++] = stack[i][j];
        }
    }

    result[pos] = '\0';

    free(stack);

    return result;
}