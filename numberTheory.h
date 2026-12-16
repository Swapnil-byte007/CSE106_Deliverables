#ifndef NUMBER_THEORY_H
#define NUMBER_THEORY_H

#include <stdbool.h>

/* Returns the greatest common divisor of a and b using the Euclidean algorithm.
   Inputs: 0 <= a,b <= 10^18. GCD(0,0) is 0. Negative inputs return -1. */
long long GCD(long long a, long long b);

/* Returns true if n is prime, otherwise false. Inputs: 0 <= n <= 10^12.
   Values below 2 (including negative values) return false. */
bool isPrime(long long n);

/* Returns nPr. Inputs: 0 <= r <= n <= 20.
   Returns 0 if r > n, and -1 for negative inputs or n > 20. */
long long nPr(int n, int r);

/* Returns nCr. Inputs: 0 <= r <= n <= 60.
   Returns 0 if r > n, and -1 for negative inputs or n > 60. */
long long nCr(int n, int r);

#endif
