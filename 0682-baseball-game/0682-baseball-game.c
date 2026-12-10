
#include <stdlib.h>
#include <string.h>

int calPoints(char** operations, int operationsSize) {
    int stack[operationsSize];
    int top = -1;

    for (int i = 0; i < operationsSize; i++) {

        if (strcmp(operations[i], "C") == 0) {
            top--;
        }
        else if (strcmp(operations[i], "D") == 0) {
            int score = 2 * stack[top];
            top++;
            stack[top] = score;
        }
        else if (strcmp(operations[i], "+") == 0) {
            int score = stack[top] + stack[top - 1];
            top++;
            stack[top] = score;
        }
        else {
            top++;
            stack[top] = atoi(operations[i]);
        }
    }

    int sum = 0;

    for (int i = 0; i <= top; i++) {
        sum += stack[i];
    }

    return sum;
}
