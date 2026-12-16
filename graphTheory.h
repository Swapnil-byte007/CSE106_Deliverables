#ifndef GRAPH_THEORY_H
#define GRAPH_THEORY_H

/* Creates an undirected random graph as an E x 2 edge list.
   Nodes are 0..N-1; 1 <= N <= 100 and 0 <= E <= N(N-1)/2.
   Returns NULL for invalid input or allocation failure. Free each row, then the outer array. */
int **createGraph(int N, int E);

/* Creates an N x N random adjacency matrix. Directed must be 0 (undirected) or 1 (directed).
   1 <= N <= 100; E <= N(N-1)/2 if undirected, or N(N-1) if directed.
   Returns NULL for invalid input or allocation failure. Free each row, then the outer array. */
int **createAdjacencyMatrix(int N, int E, int Directed);

/* Prints each node's degree (undirected) or in-degree and out-degree (directed).
   adjMatrix must be a valid N x N matrix; N and Directed must be within the limits above.
   Prints an error message for invalid arguments. Does not free the matrix. */
void printDegree(int N, int **adjMatrix, int Directed);

#endif
