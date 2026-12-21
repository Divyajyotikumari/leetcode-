#include <stdlib.h>

typedef struct {
    int to;
    int cost; // 1 if original edge goes outward (needs reversal), 0 otherwise
    int next;
} Edge;

static void dfs(int u, int parent, int* head, Edge* edges, int* changes) {
    for (int e = head[u]; e != -1; e = edges[e].next) {
        int v = edges[e].to;
        if (v == parent) {
            continue;
        }
        *changes += edges[e].cost;
        dfs(v, u, head, edges, changes);
    }
}

int minReorder(int n, int** connections, int connectionsSize, int* connectionsColSize) {
    int* head = (int*)malloc((size_t)n * sizeof(int));
    Edge* edges = (Edge*)malloc((size_t)(2 * connectionsSize) * sizeof(Edge));
    if (!head || !edges) {
        free(head);
        free(edges);
        return 0;
    }

    for (int i = 0; i < n; i++) {
        head[i] = -1;
    }

    int edgeIdx = 0;
    for (int i = 0; i < connectionsSize; i++) {
        int a = connections[i][0];
        int b = connections[i][1];

        // Original direction: a -> b (moving outward from 0 costs 1 to reverse)
        edges[edgeIdx] = (Edge){b, 1, head[a]};
        head[a] = edgeIdx++;

        // Reverse direction: b -> a (already points toward 0, costs 0)
        edges[edgeIdx] = (Edge){a, 0, head[b]};
        head[b] = edgeIdx++;
    }

    int changes = 0;
    dfs(0, -1, head, edges, &changes);

    free(head);
    free(edges);
    return changes;
}
