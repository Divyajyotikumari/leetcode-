#include <stdlib.h>

static void dfs(int city, int n, int** isConnected, int* visited) {
    visited[city] = 1;
    for (int next = 0; next < n; next++) {
        if (isConnected[city][next] == 1 && !visited[next]) {
            dfs(next, n, isConnected, visited);
        }
    }
}

int findCircleNum(int** isConnected, int isConnectedSize, int* isConnectedColSize) {
    int n = isConnectedSize;
    int* visited = (int*)calloc((size_t)n, sizeof(int));
    if (!visited) {
        return 0;
    }

    int provinces = 0;
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            provinces++;
            dfs(i, n, isConnected, visited);
        }
    }

    free(visited);
    return provinces;
}
