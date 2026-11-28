/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
static void transpose_split_tile(int M, int N, int A[N][M], int B[M][N])
{
    for (int row = 0; row < N; row += 8) {
        for (int col = 0; col < M; col += 8) {
            /* 转置左上块，暂存右上块。 */
            for (int i = row; i < row + 4; i++) {
                int a0 = A[i][col],     a1 = A[i][col + 1];
                int a2 = A[i][col + 2], a3 = A[i][col + 3];
                int a4 = A[i][col + 4], a5 = A[i][col + 5];
                int a6 = A[i][col + 6], a7 = A[i][col + 7];

                B[col][i]     = a0;
                B[col + 1][i] = a1;
                B[col + 2][i] = a2;
                B[col + 3][i] = a3;
                B[col][i + 4]     = a4;
                B[col + 1][i + 4] = a5;
                B[col + 2][i + 4] = a6;
                B[col + 3][i + 4] = a7;
            }

            /* 写入左下块，把暂存值搬到最终位置。 */
            for (int j = col; j < col + 4; j++) {
                int a0 = A[row + 4][j], a1 = A[row + 5][j];
                int a2 = A[row + 6][j], a3 = A[row + 7][j];
                int b0 = B[j][row + 4], b1 = B[j][row + 5];
                int b2 = B[j][row + 6], b3 = B[j][row + 7];

                B[j][row + 4] = a0;
                B[j][row + 5] = a1;
                B[j][row + 6] = a2;
                B[j][row + 7] = a3;
                B[j + 4][row]     = b0;
                B[j + 4][row + 1] = b1;
                B[j + 4][row + 2] = b2;
                B[j + 4][row + 3] = b3;
            }

            /* 转置右下块。 */
            for (int i = row + 4; i < row + 8; i++) {
                int a0 = A[i][col + 4], a1 = A[i][col + 5];
                int a2 = A[i][col + 6], a3 = A[i][col + 7];

                B[col + 4][i] = a0;
                B[col + 5][i] = a1;
                B[col + 6][i] = a2;
                B[col + 7][i] = a3;
            }
        }
    }
}
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    const int tile_size = M == N ? 8 : 16;
    if (M % 64 == 0 && N % 64 == 0) {
        transpose_split_tile(M, N, A, B);
        return;
    }
    for (int row = 0; row < N; row += tile_size) {
        for (int col = 0; col < M; col += tile_size) {
            int col_end = col + tile_size < M ? col + tile_size : M;

            for (int i = row; i < row + tile_size && i < N; i++) {
                int diagonal = 0;

                for (int j = col; j < col_end; j++) {
                    if (i == j)
                        diagonal = A[i][j];
                    else
                        B[j][i] = A[i][j];
                }

                if (col <= i && i < col_end)
                    B[i][i] = diagonal;
            }
        }
    }
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

