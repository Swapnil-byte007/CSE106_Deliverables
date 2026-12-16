#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "numberTheory.h"
#include "graphTheory.h"

static void free2D(int **array, int rows)
{
    int i;
    if (array == NULL) {
        return;
    }
    for (i = 0; i < rows; ++i) {
        free(array[i]);
    }
    free(array);
}

static void testNumberTheory(void)
{
    printf("\n========== NUMBER THEORY TESTS =========\n");
    printf("GCD(48, 18) = %lld  [expected: 6]\n", GCD(48, 18));
    printf("GCD(0, 725) = %lld  [expected: 725]\n", GCD(0, 725));
    printf("GCD(999999999999999937, 999999999999999929) = %lld  [expected: 1]\n",
           GCD(999999999999999937LL, 999999999999999929LL));

    printf("isPrime(1) = %s  [expected: false]\n", isPrime(1) ? "true" : "false");
    printf("isPrime(29) = %s  [expected: true]\n", isPrime(29) ? "true" : "false");
    printf("isPrime(100) = %s  [expected: false]\n", isPrime(100) ? "true" : "false");
    printf("isPrime(9999999967) = %s  [expected: true]\n",
           isPrime(9999999967LL) ? "true" : "false");

    printf("nPr(5, 0) = %lld  [expected: 1]\n", nPr(5, 0));
    printf("nPr(5, 2) = %lld  [expected: 20]\n", nPr(5, 2));
    printf("nPr(20, 20) = %lld  [expected: 2432902008176640000]\n", nPr(20, 20));
    printf("nPr(4, 6) = %lld  [expected: 0]\n", nPr(4, 6));
    printf("nPr(21, 2) = %lld  [expected: -1]\n", nPr(21, 2));

    printf("nCr(8, 0) = %lld  [expected: 1]\n", nCr(8, 0));
    printf("nCr(8, 8) = %lld  [expected: 1]\n", nCr(8, 8));
    printf("nCr(5, 2) = %lld  [expected: 10]\n", nCr(5, 2));
    printf("nCr(60, 30) = %lld  [expected: 118264581564861424]\n", nCr(60, 30));
    printf("nCr(5, 7) = %lld  [expected: 0]\n", nCr(5, 7));
    printf("nCr(-2, 1) = %lld  [expected: -1]\n", nCr(-2, 1));
}

static void printEdgeList(int **edges, int E)
{
    int i;
    if (edges == NULL) {
        printf("Could not create edge list.\n");
        return;
    }
    for (i = 0; i < E; ++i) {
        printf("Edge %d: (%d, %d)\n", i + 1, edges[i][0], edges[i][1]);
    }
}

static void printMatrix(int **matrix, int N)
{
    int i;
    int j;
    if (matrix == NULL) {
        printf("Could not create adjacency matrix.\n");
        return;
    }
    printf("     ");
    for (j = 0; j < N; ++j) {
        printf("%d ", j);
    }
    printf("\n");
    for (i = 0; i < N; ++i) {
        printf("%3d: ", i);
        for (j = 0; j < N; ++j) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

static void checkUndirectedHandshake(int **matrix, int N, int E)
{
    int i;
    int j;
    int sum = 0;
    for (i = 0; i < N; ++i) {
        for (j = 0; j < N; ++j) {
            sum += matrix[i][j];
        }
    }
    printf("Handshaking lemma: sum of degrees = %d; 2E = %d; %s\n",
           sum, 2 * E, (sum == 2 * E) ? "PASS" : "FAIL");
}

static void checkDirectedTotals(int **matrix, int N, int E)
{
    int i;
    int j;
    int inTotal = 0;
    int outTotal = 0;
    for (i = 0; i < N; ++i) {
        for (j = 0; j < N; ++j) {
            outTotal += matrix[i][j];
            inTotal += matrix[j][i];
        }
    }
    printf("Directed check: total in-degree = %d, total out-degree = %d, E = %d; %s\n",
           inTotal, outTotal, E,
           (inTotal == E && outTotal == E) ? "PASS" : "FAIL");
}

static void testGraphTheory(void)
{
    int **edges;
    int **matrix;

    printf("\n========== GRAPH THEORY TESTS =========\n");
    edges = createGraph(5, 4);
    printf("\nRandom undirected edge list (N=5, E=4):\n");
    printEdgeList(edges, 4);
    free2D(edges, 4);

    printf("\nUndirected graph A (N=5, E=6):\n");
    matrix = createAdjacencyMatrix(5, 6, 0);
    printMatrix(matrix, 5);
    if (matrix != NULL) {
        printDegree(5, matrix, 0);
        checkUndirectedHandshake(matrix, 5, 6);
    }
    free2D(matrix, 5);

    printf("\nUndirected graph B (new random call):\n");
    matrix = createAdjacencyMatrix(5, 6, 0);
    printMatrix(matrix, 5);
    if (matrix != NULL) {
        printDegree(5, matrix, 0);
        checkUndirectedHandshake(matrix, 5, 6);
    }
    free2D(matrix, 5);

    printf("\nDirected graph A (N=5, E=6):\n");
    matrix = createAdjacencyMatrix(5, 6, 1);
    printMatrix(matrix, 5);
    if (matrix != NULL) {
        printDegree(5, matrix, 1);
        checkDirectedTotals(matrix, 5, 6);
    }
    free2D(matrix, 5);

    printf("\nDirected graph B (new random call):\n");
    matrix = createAdjacencyMatrix(5, 6, 1);
    printMatrix(matrix, 5);
    if (matrix != NULL) {
        printDegree(5, matrix, 1);
        checkDirectedTotals(matrix, 5, 6);
    }
    free2D(matrix, 5);

    printf("\nInvalid graph request (N=5, E=11, undirected): ");
    matrix = createAdjacencyMatrix(5, 11, 0);
    printf("%s\n", matrix == NULL ? "PASS - returned NULL safely" : "FAIL");
    free2D(matrix, 5);
}

int main(void)
{
    printf("CSE106 PROJECT | Custom C Header Files for Number Theory and Graph Theory\n");
    printf("Student name: [YOUR NAME] | Student ID: [YOUR ID] | Section: [YOUR SECTION]\n");

    /* Seed once in the application, not inside the reusable graph library. */
    srand((unsigned int)time(NULL));

    testNumberTheory();
    testGraphTheory();
    printf("\n========== ALL TESTS COMPLETED =========\n");
    return 0;
}
#include "numberTheory.h"

long long GCD(long long a, long long b)
{
    if (a < 0 || b < 0) {
        return -1;
    }

    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

bool isPrime(long long n)
{
    long long divisor;

    if (n < 2) {
        return false;
    }
    if (n == 2 || n == 3) {
        return true;
    }
    if (n % 2 == 0 || n % 3 == 0) {
        return false;
    }

    /* Every prime greater than 3 has the form 6k-1 or 6k+1. */
    for (divisor = 5; divisor <= n / divisor; divisor += 6) {
        if (n % divisor == 0 || n % (divisor + 2) == 0) {
            return false;
        }
    }
    return true;
}

long long nPr(int n, int r)
{
    long long result = 1;
    int i;

    if (n < 0 || r < 0 || n > 20) {
        return -1;
    }
    if (r > n) {
        return 0;
    }

    for (i = 0; i < r; ++i) {
        result *= (long long)(n - i);
    }
    return result;
}

long long nCr(int n, int r)
{
    long long result = 1;
    int i;

    if (n < 0 || r < 0 || n > 60) {
        return -1;
    }
    if (r > n) {
        return 0;
    }

    if (r > n - r) {
        r = n - r;
    }

    /* This recurrence divides exactly at every step; all intermediates fit. */
    for (i = 1; i <= r; ++i) {
        result = result * (long long)(n - r + i) / (long long)i;
    }
    return result;
}
