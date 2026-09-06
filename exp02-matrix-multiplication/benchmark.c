#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Allocate memory for a matrix
int **allocateMatrix(int n)
{
    int **M = (int **)malloc(n * sizeof(int *));

    for (int i = 0; i < n; i++)
        M[i] = (int *)calloc(n, sizeof(int));

    return M;
}


// Free matrix memory
void freeMatrix(int **M, int n)
{
    for (int i = 0; i < n; i++)
        free(M[i]);

    free(M);
}


// Traditional Matrix Multiplication
void traditionalMultiply(int **A, int **B, int **C, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = 0;

            for (int k = 0; k < n; k++)
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}


// Matrix addition
void addMatrix(int **A, int **B, int **C, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}


// Matrix subtraction
void subtractMatrix(int **A, int **B, int **C, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = A[i][j] - B[i][j];
        }
    }
}


// Strassen Matrix Multiplication
void strassen(int **A, int **B, int **C, int n)
{
    // Base case
    if (n == 1)
    {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int k = n / 2;

    int **A11 = allocateMatrix(k);
    int **A12 = allocateMatrix(k);
    int **A21 = allocateMatrix(k);
    int **A22 = allocateMatrix(k);

    int **B11 = allocateMatrix(k);
    int **B12 = allocateMatrix(k);
    int **B21 = allocateMatrix(k);
    int **B22 = allocateMatrix(k);

    int **M1 = allocateMatrix(k);
    int **M2 = allocateMatrix(k);
    int **M3 = allocateMatrix(k);
    int **M4 = allocateMatrix(k);
    int **M5 = allocateMatrix(k);
    int **M6 = allocateMatrix(k);
    int **M7 = allocateMatrix(k);

    int **T1 = allocateMatrix(k);
    int **T2 = allocateMatrix(k);


    // Divide matrices into submatrices
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }


    // M1 = (A11 + A22)(B11 + B22)
    addMatrix(A11, A22, T1, k);
    addMatrix(B11, B22, T2, k);
    strassen(T1, T2, M1, k);


    // M2 = (A21 + A22)B11
    addMatrix(A21, A22, T1, k);
    strassen(T1, B11, M2, k);


    // M3 = A11(B12 - B22)
    subtractMatrix(B12, B22, T2, k);
    strassen(A11, T2, M3, k);


    // M4 = A22(B21 - B11)
    subtractMatrix(B21, B11, T2, k);
    strassen(A22, T2, M4, k);


    // M5 = (A11 + A12)B22
    addMatrix(A11, A12, T1, k);
    strassen(T1, B22, M5, k);


    // M6 = (A21 - A11)(B11 + B12)
    subtractMatrix(A21, A11, T1, k);
    addMatrix(B11, B12, T2, k);
    strassen(T1, T2, M6, k);


    // M7 = (A12 - A22)(B21 + B22)
    subtractMatrix(A12, A22, T1, k);
    addMatrix(B21, B22, T2, k);
    strassen(T1, T2, M7, k);


    // Combine results
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
            C[i][j] =
                M1[i][j] + M4[i][j] - M5[i][j] + M7[i][j];

            C[i][j + k] =
                M3[i][j] + M5[i][j];

            C[i + k][j] =
                M2[i][j] + M4[i][j];

            C[i + k][j + k] =
                M1[i][j] - M2[i][j] + M3[i][j] + M6[i][j];
        }
    }


    // Free allocated memory
    freeMatrix(A11, k);
    freeMatrix(A12, k);
    freeMatrix(A21, k);
    freeMatrix(A22, k);

    freeMatrix(B11, k);
    freeMatrix(B12, k);
    freeMatrix(B21, k);
    freeMatrix(B22, k);

    freeMatrix(M1, k);
    freeMatrix(M2, k);
    freeMatrix(M3, k);
    freeMatrix(M4, k);
    freeMatrix(M5, k);
    freeMatrix(M6, k);
    freeMatrix(M7, k);

    freeMatrix(T1, k);
    freeMatrix(T2, k);
}


int main()
{
    int sizes[] = {32, 64, 128, 256};

    printf("====================================================\n");
    printf("   MATRIX MULTIPLICATION PERFORMANCE EXPERIMENT\n");
    printf("====================================================\n");


    for (int s = 0; s < 4; s++)
    {
        int n = sizes[s];

        int **A = allocateMatrix(n);
        int **B = allocateMatrix(n);

        int **C_T = allocateMatrix(n);
        int **C_S = allocateMatrix(n);


        // Same input matrices for both algorithms
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                A[i][j] = (i + j) % 10;
                B[i][j] = (i * j + 1) % 10;
            }
        }


        double totalTraditional = 0.0;
        double totalStrassen = 0.0;


        printf("\nMatrix Size: %d x %d\n", n, n);
        printf("----------------------------------------------------\n");


        // =============================================
        // Traditional Multiplication - 5 Runs
        // =============================================

        printf("Traditional Multiplication:\n");

        for (int run = 1; run <= 5; run++)
        {
            clock_t start = clock();

            traditionalMultiply(A, B, C_T, n);

            clock_t end = clock();

            double executionTime =
                (double)(end - start) / CLOCKS_PER_SEC;

            totalTraditional += executionTime;

            printf("Run %d: %.6f seconds\n",
                   run, executionTime);
        }

        printf("Average Traditional Time: %.6f seconds\n",
               totalTraditional / 5.0);


        // =============================================
        // Strassen Multiplication - 5 Runs
        // =============================================

        printf("\nStrassen Multiplication:\n");

        for (int run = 1; run <= 5; run++)
        {
            clock_t start = clock();

            strassen(A, B, C_S, n);

            clock_t end = clock();

            double executionTime =
                (double)(end - start) / CLOCKS_PER_SEC;

            totalStrassen += executionTime;

            printf("Run %d: %.6f seconds\n",
                   run, executionTime);
        }

        printf("Average Strassen Time: %.6f seconds\n",
               totalStrassen / 5.0);


        printf("====================================================\n");


        // Free memory
        freeMatrix(A, n);
        freeMatrix(B, n);
        freeMatrix(C_T, n);
        freeMatrix(C_S, n);
    }

    return 0;
}