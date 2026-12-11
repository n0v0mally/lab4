/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, x;
    int a0, a1, a2, a3, a4, a5, a6, a7;

    /* C starts out as garbage. */
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++)
            C[i][j] = 0;
    }

    if (M % 8 != 0 || N % 8 != 0) {
        /* rare shapes: plain triple loop */
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                int sum = 0;
                for (k = 0; k < M; k++)
                    sum += A[i][k] * B[k][j];
                C[i][j] = sum;
            }
        }
        return;
    }

    /* 8x8 blocks over i and k; hold the eight A values of a row chunk in
       registers so that C[i][j] is updated from one line at a time.
       32x32: 9010 misses. */
    for (i = 0; i < N; i += 8) {
        for (k = 0; k < M; k += 8) {
            for (x = i; x < i + 8; x++) {
                a0 = A[x][k + 0];
                a1 = A[x][k + 1];
                a2 = A[x][k + 2];
                a3 = A[x][k + 3];
                a4 = A[x][k + 4];
                a5 = A[x][k + 5];
                a6 = A[x][k + 6];
                a7 = A[x][k + 7];
                for (j = 0; j < N; j++)
                    C[x][j] += a0 * B[k + 0][j] + a1 * B[k + 1][j] +
                               a2 * B[k + 2][j] + a3 * B[k + 3][j] +
                               a4 * B[k + 4][j] + a5 * B[k + 5][j] +
                               a6 * B[k + 6][j] + a7 * B[k + 7][j];
            }
        }
    }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
