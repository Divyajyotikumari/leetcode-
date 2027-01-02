#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int calculate(char* s) {
    size_t len = strlen(s);
    long long* stack = (long long*)malloc(len * sizeof(long long));
    if (!stack) {
        return 0;
    }

    int top = -1;
    long long result = 0;
    long long num = 0;
    long long sign = 1;

    for (size_t i = 0; i < len; i++) {
        char c = s[i];

        if (isdigit((unsigned char)c)) {
            num = num * 10 + (c - '0');
        } else if (c == '+') {
            result += sign * num;
            num = 0;
            sign = 1;
        } else if (c == '-') {
            result += sign * num;
            num = 0;
            sign = -1;
        } else if (c == '(') {
            stack[++top] = result;
            stack[++top] = sign;
            result = 0;
            sign = 1;
        } else if (c == ')') {
            result += sign * num;
            num = 0;
            result *= stack[top--];
            result += stack[top--];
        }
    }

    result += sign * num;

    free(stack);
    return (int)result;
}
