
int* asteroidCollision(int* asteroids, int asteroidsSize, int* returnSize) {
    int* stack = (int*)malloc(asteroidsSize * sizeof(int));
    int top = 0;

    for (int i = 0; i < asteroidsSize; i++) {
        int curr = asteroids[i];
        int alive = 1;

        while (alive && curr < 0 && top > 0 && stack[top - 1] > 0) {

            if (stack[top - 1] < -curr) {
                top--;
            }
            else if (stack[top - 1] == -curr) {
                top--;
                alive = 0;
            }
            else {
                alive = 0;
            }
        }

        if (alive) {
            stack[top++] = curr;
        }
    }

    *returnSize = top;
    return stack;
}
