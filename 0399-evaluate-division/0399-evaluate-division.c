#include <stdlib.h>
#include <string.h>

typedef struct {
    int to;
    double weight;
    int next;
} Edge;

static int getVarId(char* name, char** vars, int* varCount, int create) {
    for (int i = 0; i < *varCount; i++) {
        if (strcmp(vars[i], name) == 0) {
            return i;
        }
    }
    if (!create) {
        return -1;
    }
    vars[*varCount] = name;
    return (*varCount)++;
}

static double dfs(int curr, int target, int* head, Edge* edges, int* visited) {
    if (curr == target) {
        return 1.0;
    }
    visited[curr] = 1;

    for (int e = head[curr]; e != -1; e = edges[e].next) {
        int nextNode = edges[e].to;
        if (!visited[nextNode]) {
            double res = dfs(nextNode, target, head, edges, visited);
            if (res != -1.0) {
                return edges[e].weight * res;
            }
        }
    }
    return -1.0;
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
double* calcEquation(char*** equations, int equationsSize, int* equationsColSize,
                     double* values, int valuesSize,
                     char*** queries, int queriesSize, int* queriesColSize,
                     int* returnSize) {
    int maxVars = equationsSize * 2;
    char** vars = (char**)malloc((size_t)(maxVars > 0 ? maxVars : 1) * sizeof(char*));
    int* head = (int*)malloc((size_t)(maxVars > 0 ? maxVars : 1) * sizeof(int));
    Edge* edges = (Edge*)malloc((size_t)(equationsSize * 2 > 0 ? equationsSize * 2 : 1) * sizeof(Edge));

    for (int i = 0; i < maxVars; i++) {
        head[i] = -1;
    }

    int varCount = 0;
    int edgeIdx = 0;

    for (int i = 0; i < equationsSize; i++) {
        int u = getVarId(equations[i][0], vars, &varCount, 1);
        int v = getVarId(equations[i][1], vars, &varCount, 1);

        // u / v = values[i]
        edges[edgeIdx] = (Edge){v, values[i], head[u]};
        head[u] = edgeIdx++;

        // v / u = 1.0 / values[i]
        edges[edgeIdx] = (Edge){u, 1.0 / values[i], head[v]};
        head[v] = edgeIdx++;
    }

    double* results = (double*)malloc((size_t)queriesSize * sizeof(double));
    *returnSize = queriesSize;

    int* visited = (int*)malloc((size_t)(varCount > 0 ? varCount : 1) * sizeof(int));

    for (int i = 0; i < queriesSize; i++) {
        int src = getVarId(queries[i][0], vars, &varCount, 0);
        int dst = getVarId(queries[i][1], vars, &varCount, 0);

        if (src == -1 || dst == -1) {
            results[i] = -1.0;
        } else if (src == dst) {
            results[i] = 1.0;
        } else {
            memset(visited, 0, (size_t)varCount * sizeof(int));
            results[i] = dfs(src, dst, head, edges, visited);
        }
    }

    free(vars);
    free(head);
    free(edges);
    free(visited);
    return results;
}
