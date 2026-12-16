#include "graphTheory.h"

#include <stdio.h>
#include <stdlib.h>

static int **allocateMatrix(int rows, int columns)
{
    int **matrix;
    int i;

    matrix = (int **)calloc((size_t)(rows > 0 ? rows : 1), sizeof(*matrix));
    if (matrix == NULL) {
        return NULL;
    }

    for (i = 0; i < rows; ++i) {
        matrix[i] = (int *)calloc((size_t)(columns > 0 ? columns : 1), sizeof(**matrix));
        if (matrix[i] == NULL) {
            int j;
            for (j = 0; j < i; ++j) {
                free(matrix[j]);
            }
            free(matrix);
            return NULL;
        }
    }
    return matrix;
}

static void shufflePairs(int (*pairs)[2], int count)
{
    int i;
    for (i = count - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int first = pairs[i][0];
        int second = pairs[i][1];
        pairs[i][0] = pairs[j][0];
        pairs[i][1] = pairs[j][1];
        pairs[j][0] = first;
        pairs[j][1] = second;
    }
}

int **createGraph(int N, int E)
{
    int maximum;
    int (*pairs)[2];
    int **edges;
    int u;
    int v;
    int index = 0;
    int i;

    if (N < 1 || N > 100 || E < 0) {
        return NULL;
    }
    maximum = N * (N - 1) / 2;
    if (E > maximum) {
        return NULL;
    }

    pairs = (int (*)[2])malloc((size_t)(maximum > 0 ? maximum : 1) * sizeof(*pairs));
    if (pairs == NULL) {
        return NULL;
    }

    for (u = 0; u < N; ++u) {
        for (v = u + 1; v < N; ++v) {
            pairs[index][0] = u;
            pairs[index][1] = v;
            ++index;
        }
    }
    shufflePairs(pairs, maximum);

    edges = allocateMatrix(E, 2);
    if (edges == NULL) {
        free(pairs);
        return NULL;
    }
    for (i = 0; i < E; ++i) {
        edges[i][0] = pairs[i][0];
        edges[i][1] = pairs[i][1];
    }

    free(pairs);
    return edges;
}

int **createAdjacencyMatrix(int N, int E, int Directed)
{
    int maximum;
    int (*pairs)[2];
    int **matrix;
    int u;
    int v;
    int index = 0;
    int i;

    if (N < 1 || N > 100 || E < 0 || (Directed != 0 && Directed != 1)) {
        return NULL;
    }
    maximum = (Directed == 1) ? N * (N - 1) : N * (N - 1) / 2;
    if (E > maximum) {
        return NULL;
    }

    pairs = (int (*)[2])malloc((size_t)(maximum > 0 ? maximum : 1) * sizeof(*pairs));
    if (pairs == NULL) {
        return NULL;
    }

    for (u = 0; u < N; ++u) {
        for (v = 0; v < N; ++v) {
            if (u == v) {
                continue;
            }
            if (Directed == 0 && u > v) {
                continue;
            }
            pairs[index][0] = u;
            pairs[index][1] = v;
            ++index;
        }
    }
    shufflePairs(pairs, maximum);

    matrix = allocateMatrix(N, N);
    if (matrix == NULL) {
        free(pairs);
        return NULL;
    }

    for (i = 0; i < E; ++i) {
        u = pairs[i][0];
        v = pairs[i][1];
        matrix[u][v] = 1;
        if (Directed == 0) {
            matrix[v][u] = 1;
        }
    }

    free(pairs);
    return matrix;
}

void printDegree(int N, int **adjMatrix, int Directed)
{
    int node;
    int other;

    if (N < 1 || N > 100 || adjMatrix == NULL || (Directed != 0 && Directed != 1)) {
        printf("Error: invalid arguments passed to printDegree.\n");
        return;
    }

    for (node = 0; node < N; ++node) {
        int inDegree = 0;
        int outDegree = 0;
        for (other = 0; other < N; ++other) {
            if (Directed == 0) {
                outDegree += adjMatrix[node][other];
            } else {
                outDegree += adjMatrix[node][other];
                inDegree += adjMatrix[other][node];
            }
        }

        if (Directed == 0) {
            printf("Node %d: degree = %d\n", node, outDegree);
        } else {
            printf("Node %d: in-degree = %d, out-degree = %d\n",
                   node, inDegree, outDegree);
        }
    }
}
