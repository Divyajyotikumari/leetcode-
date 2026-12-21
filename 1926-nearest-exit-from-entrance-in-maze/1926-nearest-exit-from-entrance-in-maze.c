#include <stdlib.h>

typedef struct {
    int r;
    int c;
    int dist;
} Node;

int nearestExit(char** maze, int mazeSize, int* mazeColSize, int* entrance, int entranceSize) {
    int rows = mazeSize;
    int cols = mazeColSize[0];
    int startR = entrance[0];
    int startC = entrance[1];

    Node* queue = (Node*)malloc((size_t)(rows * cols) * sizeof(Node));
    if (!queue) {
        return -1;
    }

    int front = 0;
    int back = 0;

    // Mark entrance as visited by turning it into a wall '+'
    maze[startR][startC] = '+';
    queue[back++] = (Node){startR, startC, 0};

    int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    while (front < back) {
        Node curr = queue[front++];

        for (int d = 0; d < 4; d++) {
            int nr = curr.r + dirs[d][0];
            int nc = curr.c + dirs[d][1];

            // Skip out-of-bounds or wall/visited cells
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || maze[nr][nc] == '+') {
                continue;
            }

            // If on the border, this is the nearest exit
            if (nr == 0 || nr == rows - 1 || nc == 0 || nc == cols - 1) {
                free(queue);
                return curr.dist + 1;
            }

            // Mark as visited and enqueue
            maze[nr][nc] = '+';
            queue[back++] = (Node){nr, nc, curr.dist + 1};
        }
    }

    free(queue);
    return -1;
}
