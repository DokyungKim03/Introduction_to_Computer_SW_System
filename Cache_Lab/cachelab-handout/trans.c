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
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    if (M == 32 && N == 32) {
        for (int i = 0; i < N; i += 8) {
            for (int j = 0; j < M; j += 8) {
                for (int blockI = i; blockI < i + 8 && blockI < N; blockI++) {
                    if (i == j) {
                        if (j + 7 < M) {
                            int reg0, reg1, reg2, reg3, reg4, reg5, reg6, reg7;
                            reg0 = A[blockI][j];
                            reg1 = A[blockI][j + 1];
                            reg2 = A[blockI][j + 2];
                            reg3 = A[blockI][j + 3];
                            reg4 = A[blockI][j + 4];
                            reg5 = A[blockI][j + 5];
                            reg6 = A[blockI][j + 6];
                            reg7 = A[blockI][j + 7];

                            B[j][blockI] = reg0;
                            B[j + 1][blockI] = reg1;
                            B[j + 2][blockI] = reg2;
                            B[j + 3][blockI] = reg3;
                            B[j + 4][blockI] = reg4;
                            B[j + 5][blockI] = reg5;
                            B[j + 6][blockI] = reg6;
                            B[j + 7][blockI] = reg7;
                        }
                        else {
                            for (int blockJ = j; blockJ < j + 8 && blockJ < M; blockJ++) B[blockJ][blockI] = A[blockI][blockJ];
                        }
                    }
                    else {
                        for (int blockJ = j; blockJ < j + 8 && blockJ < M; blockJ++) B[blockJ][blockI] = A[blockI][blockJ];
                    }
                }
            }
        }
    }
    else if (M == 64 && N == 64) {
        for (int i = 0; i < N; i += 8) {
            for (int j = 0; j < M; j += 8) {
                for (int blockI = i; blockI < i + 4; blockI++) {
                    int reg0, reg1, reg2, reg3, reg4, reg5, reg6, reg7;

                    reg0 = A[blockI][j];
                    reg1 = A[blockI][j + 1];
                    reg2 = A[blockI][j + 2];
                    reg3 = A[blockI][j + 3];
                    reg4 = A[blockI][j + 4];
                    reg5 = A[blockI][j + 5];
                    reg6 = A[blockI][j + 6];
                    reg7 = A[blockI][j + 7];

                    B[j][blockI] = reg0;
                    B[j + 1][blockI] = reg1;
                    B[j + 2][blockI] = reg2;
                    B[j + 3][blockI] = reg3;

                    B[j][blockI + 4] = reg4;
                    B[j + 1][blockI + 4] = reg5;
                    B[j + 2][blockI + 4] = reg6;
                    B[j + 3][blockI + 4] = reg7;
                }
                for (int blockJ = j; blockJ < j + 4; blockJ++) {
                    int reg0, reg1, reg2, reg3, reg4, reg5, reg6, reg7;

                    reg0 = A[i + 4][blockJ];
                    reg1 = A[i + 5][blockJ];
                    reg2 = A[i + 6][blockJ];
                    reg3 = A[i + 7][blockJ];

                    reg4 = B[blockJ][i + 4];
                    reg5 = B[blockJ][i + 5];
                    reg6 = B[blockJ][i + 6];
                    reg7 = B[blockJ][i + 7];

                    B[blockJ][i + 4] = reg0;
                    B[blockJ][i + 5] = reg1;
                    B[blockJ][i + 6] = reg2;
                    B[blockJ][i + 7] = reg3;

                    B[blockJ + 4][i] = reg4;
                    B[blockJ + 4][i + 1] = reg5;
                    B[blockJ + 4][i + 2] = reg6;
                    B[blockJ + 4][i + 3] = reg7;
                }
                for (int blockI = i + 4; blockI < i + 8; blockI++) {
                    int reg0, reg1, reg2, reg3;

                    reg0 = A[blockI][j + 4];
                    reg1 = A[blockI][j + 5];
                    reg2 = A[blockI][j + 6];
                    reg3 = A[blockI][j + 7];

                    B[j + 4][blockI] = reg0;
                    B[j + 5][blockI] = reg1;
                    B[j + 6][blockI] = reg2;
                    B[j + 7][blockI] = reg3;
                }
            }
        }
    }
    else if (M == 61 && N == 67) {
        int blockSize = 17;
        for (int i = 0; i < N; i += blockSize) {
            for (int j = 0; j < M; j += blockSize) {
                for (int x = i; x < i + blockSize && x < N; x++) {
                    for (int y = j; y < j + blockSize && y < M; y++) {
                        B[y][x] = A[x][y];
                    }
                }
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

char coltrans[] = "column-wise transpose";
void columnWise_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int tmp;

    for (int j = 0; j < M; j++) {
        for (int i = 0; i < N; i++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }
}

char block8_trans[] = "8x8 block transpose";
void block8_transpose(int M, int N, int A[N][M], int B[M][N]) {

    for (int i = 0; i < N; i += 8) {
        for (int j = 0; j < M; j += 8) {
            for (int blockI = i; blockI < i + 8 && blockI < N; blockI++) {
                if (i == j) {
                    if (j + 7 < M) {
                        int reg0, reg1, reg2, reg3, reg4, reg5, reg6, reg7;
                        reg0 = A[blockI][j];
                        reg1 = A[blockI][j + 1];
                        reg2 = A[blockI][j + 2];
                        reg3 = A[blockI][j + 3];
                        reg4 = A[blockI][j + 4];
                        reg5 = A[blockI][j + 5];
                        reg6 = A[blockI][j + 6];
                        reg7 = A[blockI][j + 7];

                        B[j][blockI] = reg0;
                        B[j + 1][blockI] = reg1;
                        B[j + 2][blockI] = reg2;
                        B[j + 3][blockI] = reg3;
                        B[j + 4][blockI] = reg4;
                        B[j + 5][blockI] = reg5;
                        B[j + 6][blockI] = reg6;
                        B[j + 7][blockI] = reg7;
                    }
                    else {
                        for (int blockJ = j; blockJ < j + 8 && blockJ < M; blockJ++) B[blockJ][blockI] = A[blockI][blockJ];
                    }
                }
                else {
                    for (int blockJ = j; blockJ < j + 8 && blockJ < M; blockJ++) B[blockJ][blockI] = A[blockI][blockJ];
                }
            }
        }
    }
}

char block4_trans[] = "4x4 block transpose";
void block4_transpose(int M, int N, int A[N][M], int B[M][N]) {

    for (int i = 0; i < N; i += 4) {
        for (int j = 0; j < M; j += 4) {
            for (int blockI = i; blockI < i + 4 && blockI < N; blockI++) {
                if (i == j) {
                    if (i + 3 < N && j + 3 < M) {
                        int reg0, reg1, reg2, reg3;
                        reg0 = A[blockI][j];
                        reg1 = A[blockI][j + 1];
                        reg2 = A[blockI][j + 2];
                        reg3 = A[blockI][j + 3];

                        B[j][blockI] = reg0;
                        B[j + 1][blockI] = reg1;
                        B[j + 2][blockI] = reg2;
                        B[j + 3][blockI] = reg3;
                    }
                    else {
                        for (int blockJ = j; blockJ < j + 4 && blockJ < M; blockJ++) B[blockJ][blockI] = A[blockI][blockJ];
                    }
                }
                else {
                    for (int blockJ = j; blockJ < j + 4 && blockJ < M; blockJ++) B[blockJ][blockI] = A[blockI][blockJ];
                }
            }
        }
    }
}

char block4reg_trans[] = "4x4 block with register transpose";
void block4reg_transpose(int M, int N, int A[N][M], int B[M][N]) {

    for (int i = 0; i < N; i += 4) {
        for (int j = 0; j < M; j += 4) {
            for (int blockI = i; blockI < i + 4 && blockI < N; blockI++) {
                if (i + 3 < N && j + 3 < M) {
                    int reg0, reg1, reg2, reg3;
                    reg0 = A[blockI][j];
                    reg1 = A[blockI][j + 1];
                    reg2 = A[blockI][j + 2];
                    reg3 = A[blockI][j + 3];

                    B[j][blockI] = reg0;
                    B[j + 1][blockI] = reg1;
                    B[j + 2][blockI] = reg2;
                    B[j + 3][blockI] = reg3;
                }
                else {
                    for (int blockJ = j; blockJ < j + 4 && blockJ < M; blockJ++) B[blockJ][blockI] = A[blockI][blockJ];
                }
            }
        }
    }
}

char block4regCol_trans[] = "columnwise 4x4 block with register transpose";
void block4regCol_transpose(int M, int N, int A[N][M], int B[M][N]) {

    for (int j = 0; j < M; j += 4) {
        for (int i = 0; i < N; i += 4) {
            for (int blockI = i; blockI < i + 4 && blockI < N; blockI++) {
                if (i + 3 < N && j + 3 < M) {
                    int reg0, reg1, reg2, reg3;
                    reg0 = A[blockI][j];
                    reg1 = A[blockI][j + 1];
                    reg2 = A[blockI][j + 2];
                    reg3 = A[blockI][j + 3];

                    B[j][blockI] = reg0;
                    B[j + 1][blockI] = reg1;
                    B[j + 2][blockI] = reg2;
                    B[j + 3][blockI] = reg3;
                }
                else {
                    for (int blockJ = j; blockJ < j + 4 && blockJ < M; blockJ++) B[blockJ][blockI] = A[blockI][blockJ];
                }
            }
        }
    }
}

char block8part[] = "8x8 block with partition transpose";
void block8part_transpose(int M, int N, int A[N][M], int B[M][N]) {
    for (int i = 0; i < N; i += 8) {
        for (int j = 0; j < M; j += 8) {
            for (int blockI = i; blockI < i + 4; blockI++) {
                for (int blockJ = j; blockJ < j + 4; blockJ++) {
                    B[blockJ][blockI] = A[blockI][blockJ];
                    B[blockJ][blockI + 4] = A[blockI][blockJ + 4];
                }
            }

            for (int blockJ = j; blockJ < j + 4; blockJ++) {

                int reg0, reg1, reg2, reg3;

                reg0 = B[blockJ][i + 4];
                reg1 = B[blockJ][i + 5];
                reg2 = B[blockJ][i + 6];
                reg3 = B[blockJ][i + 7];

                B[blockJ][i + 4] = A[i + 4][blockJ];
                B[blockJ][i + 5] = A[i + 5][blockJ];
                B[blockJ][i + 6] = A[i + 6][blockJ];
                B[blockJ][i + 7] = A[i + 7][blockJ];

                B[blockJ + 4][i] = reg0;
                B[blockJ + 4][i + 1] = reg1;
                B[blockJ + 4][i + 2] = reg2;
                B[blockJ + 4][i + 3] = reg3;
            }

            for (int blockI = i + 4; blockI < i + 8; blockI++) {
                for (int blockJ = j + 4; blockJ < j + 8; blockJ++) B[blockJ][blockI] = A[blockI][blockJ];
            }
        }
    }
}


char block8partReg[] = "8x8 block with partition and register transpose";
void block8partReg_transpose(int M, int N, int A[N][M], int B[M][N]) {
    for (int i = 0; i < N; i += 8) {
        for (int j = 0; j < M; j += 8) {
            for (int blockI = i; blockI < i + 4; blockI++) {
                int reg0, reg1, reg2, reg3, reg4, reg5, reg6, reg7;

                reg0 = A[blockI][j];
                reg1 = A[blockI][j + 1];
                reg2 = A[blockI][j + 2];
                reg3 = A[blockI][j + 3];
                reg4 = A[blockI][j + 4];
                reg5 = A[blockI][j + 5];
                reg6 = A[blockI][j + 6];
                reg7 = A[blockI][j + 7];

                B[j][blockI] = reg0;
                B[j + 1][blockI] = reg1;
                B[j + 2][blockI] = reg2;
                B[j + 3][blockI] = reg3;

                B[j][blockI + 4] = reg4;
                B[j + 1][blockI + 4] = reg5;
                B[j + 2][blockI + 4] = reg6;
                B[j + 3][blockI + 4] = reg7;
            }
            for (int blockJ = j; blockJ < j + 4; blockJ++) {
                int reg0, reg1, reg2, reg3, reg4, reg5, reg6, reg7;

                reg0 = A[i + 4][blockJ];
                reg1 = A[i + 5][blockJ];
                reg2 = A[i + 6][blockJ];
                reg3 = A[i + 7][blockJ];

                reg4 = B[blockJ][i + 4];
                reg5 = B[blockJ][i + 5];
                reg6 = B[blockJ][i + 6];
                reg7 = B[blockJ][i + 7];

                B[blockJ][i + 4] = reg0;
                B[blockJ][i + 5] = reg1;
                B[blockJ][i + 6] = reg2;
                B[blockJ][i + 7] = reg3;

                B[blockJ + 4][i] = reg4;
                B[blockJ + 4][i + 1] = reg5;
                B[blockJ + 4][i + 2] = reg6;
                B[blockJ + 4][i + 3] = reg7;
            }
            for (int blockI = i + 4; blockI < i + 8; blockI++) {
                int reg0, reg1, reg2, reg3;

                reg0 = A[blockI][j + 4];
                reg1 = A[blockI][j + 5];
                reg2 = A[blockI][j + 6];
                reg3 = A[blockI][j + 7];

                B[j + 4][blockI] = reg0;
                B[j + 5][blockI] = reg1;
                B[j + 6][blockI] = reg2;
                B[j + 7][blockI] = reg3;
            }
        }
    }
}

char block9_trans[] = "9x9 block transpose";
void block9_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int blockSize = 9;
    for (int i = 0; i < N; i += blockSize) {
        for (int j = 0; j < M; j += blockSize) {
            for (int x = i; x < i + blockSize && x < N; x++) {
                for (int y = j; y < j + blockSize && y < M; y++) {
                    B[y][x] = A[x][y];
                }
            }
        }
    }
}

char block10_trans[] = "10x10 block transpose";
void block10_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int blockSize = 10;
    for (int i = 0; i < N; i += blockSize) {
        for (int j = 0; j < M; j += blockSize) {
            for (int x = i; x < i + blockSize && x < N; x++) {
                for (int y = j; y < j + blockSize && y < M; y++) {
                    B[y][x] = A[x][y];
                }
            }
        }
    }
}

char block11_trans[] = "11x11 block transpose";
void block11_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int blockSize = 11;
    for (int i = 0; i < N; i += blockSize) {
        for (int j = 0; j < M; j += blockSize) {
            for (int x = i; x < i + blockSize && x < N; x++) {
                for (int y = j; y < j + blockSize && y < M; y++) {
                    B[y][x] = A[x][y];
                }
            }
        }
    }
}

char block12_trans[] = "12x12 block transpose";
void block12_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int blockSize = 12;
    for (int i = 0; i < N; i += blockSize) {
        for (int j = 0; j < M; j += blockSize) {
            for (int x = i; x < i + blockSize && x < N; x++) {
                for (int y = j; y < j + blockSize && y < M; y++) {
                    B[y][x] = A[x][y];
                }
            }
        }
    }
}

char block13_trans[] = "13x13 block transpose";
void block13_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int blockSize = 13;
    for (int i = 0; i < N; i += blockSize) {
        for (int j = 0; j < M; j += blockSize) {
            for (int x = i; x < i + blockSize && x < N; x++) {
                for (int y = j; y < j + blockSize && y < M; y++) {
                    B[y][x] = A[x][y];
                }
            }
        }
    }
}

char block14_trans[] = "14x14 block transpose";
void block14_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int blockSize = 14;
    for (int i = 0; i < N; i += blockSize) {
        for (int j = 0; j < M; j += blockSize) {
            for (int x = i; x < i + blockSize && x < N; x++) {
                for (int y = j; y < j + blockSize && y < M; y++) {
                    B[y][x] = A[x][y];
                }
            }
        }
    }
}

char block15_trans[] = "15x15 block transpose";
void block15_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int blockSize = 15;
    for (int i = 0; i < N; i += blockSize) {
        for (int j = 0; j < M; j += blockSize) {
            for (int x = i; x < i + blockSize && x < N; x++) {
                for (int y = j; y < j + blockSize && y < M; y++) {
                    B[y][x] = A[x][y];
                }
            }
        }
    }
}

char block16_trans[] = "16x16 block transpose";
void block16_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int blockSize = 16;
    for (int i = 0; i < N; i += blockSize) {
        for (int j = 0; j < M; j += blockSize) {
            for (int x = i; x < i + blockSize && x < N; x++) {
                for (int y = j; y < j + blockSize && y < M; y++) {
                    B[y][x] = A[x][y];
                }
            }
        }
    }
}

char block17_trans[] = "17x17 block transpose";
void block17_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int blockSize = 17;
    for (int i = 0; i < N; i += blockSize) {
        for (int j = 0; j < M; j += blockSize) {
            for (int x = i; x < i + blockSize && x < N; x++) {
                for (int y = j; y < j + blockSize && y < M; y++) {
                    B[y][x] = A[x][y];
                }
            }
        }
    }
}

char block18_trans[] = "18x18 block transpose";
void block18_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int blockSize = 18;
    for (int i = 0; i < N; i += blockSize) {
        for (int j = 0; j < M; j += blockSize) {
            for (int x = i; x < i + blockSize && x < N; x++) {
                for (int y = j; y < j + blockSize && y < M; y++) {
                    B[y][x] = A[x][y];
                }
            }
        }
    }
}

char block19_trans[] = "19x19 block transpose";
void block19_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int blockSize = 19;
    for (int i = 0; i < N; i += blockSize) {
        for (int j = 0; j < M; j += blockSize) {
            for (int x = i; x < i + blockSize && x < N; x++) {
                for (int y = j; y < j + blockSize && y < M; y++) {
                    B[y][x] = A[x][y];
                }
            }
        }
    }
}


char block20_trans[] = "20x20 block transpose";
void block20_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int blockSize = 20;
    for (int i = 0; i < N; i += blockSize) {
        for (int j = 0; j < M; j += blockSize) {
            for (int x = i; x < i + blockSize && x < N; x++) {
                for (int y = j; y < j + blockSize && y < M; y++) {
                    B[y][x] = A[x][y];
                }
            }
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
    registerTransFunction(columnWise_transpose, coltrans);
    registerTransFunction(block8_transpose, block8_trans);
    registerTransFunction(block4_transpose, block4_trans);
    registerTransFunction(block4reg_transpose, block4reg_trans);
    registerTransFunction(block4regCol_transpose, block4regCol_trans);
    registerTransFunction(block8part_transpose, block8part);
    registerTransFunction(block8partReg_transpose, block8partReg);
    registerTransFunction(block9_transpose, block9_trans);
    registerTransFunction(block10_transpose, block10_trans);
    registerTransFunction(block11_transpose, block11_trans);
    registerTransFunction(block12_transpose, block12_trans);
    registerTransFunction(block13_transpose, block13_trans);
    registerTransFunction(block14_transpose, block14_trans);
    registerTransFunction(block15_transpose, block15_trans);
    registerTransFunction(block16_transpose, block16_trans);
    registerTransFunction(block17_transpose, block17_trans);
    registerTransFunction(block18_transpose, block18_trans);
    registerTransFunction(block19_transpose, block19_trans);
    registerTransFunction(block20_transpose, block20_trans);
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