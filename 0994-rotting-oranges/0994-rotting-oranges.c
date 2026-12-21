#include <stdlib.h>

typedef struct {
    int r;
    int c;
} Cell;

int orangesRotting(int** grid, int gridSize, int* gridColSize) {
    int rows = gridSize;
    int cols = gridColSize[0];

    Cell* queue = (Cell*)malloc((size_t)(rows * cols) * sizeof(Cell));
    if (!queue) {
        return -1;
    }

    int front = 0;
    int back = 0;
    int fresh = 0;

    // Enqueue all initially rotten oranges and count fresh oranges
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] == 2) {
                queue[back++] = (Cell){r, c};
            } else if (grid[r][c] == 1) {
                fresh++;
            }
        }
    }

    // If there are no fresh oranges at minute 0, return 0
    if (fresh == 0) {
        free(queue);
        return 0;
    }

    int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int minutes = 0;

    while (front < back && fresh > 0) {
        int levelSize = back - front;
        for (int i = 0; i < levelSize; i++) {
            Cell curr = queue[front++];

            for (int d = 0; d < 4; d++) {
                int nr = curr.r + dirs[d][0];
                int nc = curr.c + dirs[d][1];

                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2;
                    fresh--;
                    queue[back++] = (Cell){nr, nc};
                }
            }
        }
        minutes++;
    }

    free(queue);
    return (fresh == 0) ? minutes : -1;
}
