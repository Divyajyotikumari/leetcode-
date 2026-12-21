#include <stdlib.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* dailyTemperatures(int* temperatures, int temperaturesSize, int* returnSize) {
    *returnSize = temperaturesSize;
    int* answer = (int*)calloc((size_t)temperaturesSize, sizeof(int));
    int* stack = (int*)malloc((size_t)temperaturesSize * sizeof(int));
    if (!answer || !stack) {
        free(answer);
        free(stack);
        *returnSize = 0;
        return NULL;
    }

    int top = -1; // index of top element in stack

    for (int i = 0; i < temperaturesSize; i++) {
        while (top >= 0 && temperatures[i] > temperatures[stack[top]]) {
            int prevDay = stack[top--];
            answer[prevDay] = i - prevDay;
        }
        stack[++top] = i;
    }

    free(stack);
    return answer;
}
