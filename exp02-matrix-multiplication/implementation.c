#include <stdio.h>
#include <stdlib.h>

#define MAX 128

// =====================================================
// TRADITIONAL MATRIX MULTIPLICATION
// =====================================================

void traditionalMultiply(int A[][MAX], int B[][MAX],
                         int C[][MAX], int n)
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


// =====================================================
// MATRIX ADDITION AND SUBTRACTION
// Used by Strassen's algorithm
// =====================================================

void addMatrix(int A[][MAX], int B[][MAX],
               int C[][MAX], int n)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}


void subtractMatrix(int A[][MAX], int B[][MAX],
                    int C[][MAX], int n)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
}


// =====================================================
// STRASSEN MATRIX MULTIPLICATION
// =====================================================

void strassen(int A[][MAX], int B[][MAX],
              int C[][MAX], int n)
{
    // Base case
    if (n == 1)
    {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int size = n / 2;

    int A11[MAX][MAX] = {0};
    int A12[MAX][MAX] = {0};
    int A21[MAX][MAX] = {0};
    int A22[MAX][MAX] = {0};

    int B11[MAX][MAX] = {0};
    int B12[MAX][MAX] = {0};
    int B21[MAX][MAX] = {0};
    int B22[MAX][MAX] = {0};

    int M1[MAX][MAX] = {0};
    int M2[MAX][MAX] = {0};
    int M3[MAX][MAX] = {0};
    int M4[MAX][MAX] = {0};
    int M5[MAX][MAX] = {0};
    int M6[MAX][MAX] = {0};
    int M7[MAX][MAX] = {0};

    int temp1[MAX][MAX] = {0};
    int temp2[MAX][MAX] = {0};


    // Divide A and B into four sub-matrices
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + size];
            A21[i][j] = A[i + size][j];
            A22[i][j] = A[i + size][j + size];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + size];
            B21[i][j] = B[i + size][j];
            B22[i][j] = B[i + size][j + size];
        }
    }


    // M1 = (A11 + A22)(B11 + B22)
    addMatrix(A11, A22, temp1, size);
    addMatrix(B11, B22, temp2, size);
    strassen(temp1, temp2, M1, size);


    // M2 = (A21 + A22)B11
    addMatrix(A21, A22, temp1, size);
    strassen(temp1, B11, M2, size);


    // M3 = A11(B12 - B22)
    subtractMatrix(B12, B22, temp2, size);
    strassen(A11, temp2, M3, size);


    // M4 = A22(B21 - B11)
    subtractMatrix(B21, B11, temp2, size);
    strassen(A22, temp2, M4, size);


    // M5 = (A11 + A12)B22
    addMatrix(A11, A12, temp1, size);
    strassen(temp1, B22, M5, size);


    // M6 = (A21 - A11)(B11 + B12)
    subtractMatrix(A21, A11, temp1, size);
    addMatrix(B11, B12, temp2, size);
    strassen(temp1, temp2, M6, size);


    // M7 = (A12 - A22)(B21 + B22)
    subtractMatrix(A12, A22, temp1, size);
    addMatrix(B21, B22, temp2, size);
    strassen(temp1, temp2, M7, size);


    // Combine the four result matrices
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            // C11 = M1 + M4 - M5 + M7
            C[i][j] =
                M1[i][j] + M4[i][j]
                - M5[i][j] + M7[i][j];

            // C12 = M3 + M5
            C[i][j + size] =
                M3[i][j] + M5[i][j];

            // C21 = M2 + M4
            C[i + size][j] =
                M2[i][j] + M4[i][j];

            // C22 = M1 - M2 + M3 + M6
            C[i + size][j + size] =
                M1[i][j] - M2[i][j]
                + M3[i][j] + M6[i][j];
        }
    }
}


// =====================================================
// DISPLAY MATRIX
// =====================================================

void displayMatrix(int matrix[][MAX], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%5d", matrix[i][j]);
        }

        printf("\n");
    }
}


// =====================================================
// GENERATE RANDOM MATRIX
// =====================================================

void generateMatrix(int matrix[][MAX], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            matrix[i][j] = rand() % 10;
        }
    }
}


// =====================================================
// MAIN PROGRAM
// =====================================================

int main()
{
    static int A[MAX][MAX];
    static int B[MAX][MAX];

    static int C_T[MAX][MAX];
    static int C_S[MAX][MAX];


    // =================================================
    // SMALL 4 x 4 DEMONSTRATION
    // =================================================

    int n = 4;

    int demoA[4][4] =
    {
        {1, 2, 3, 4},
        {2, 3, 4, 5},
        {3, 4, 5, 6},
        {4, 5, 6, 7}
    };

    int demoB[4][4] =
    {
        {1, 2, 2, 2},
        {2, 1, 2, 2},
        {2, 2, 1, 2},
        {2, 2, 2, 1}
    };


    // Copy demonstration matrices
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            A[i][j] = demoA[i][j];
            B[i][j] = demoB[i][j];
        }
    }


    traditionalMultiply(A, B, C_T, n);
    strassen(A, B, C_S, n);


    printf("========================================\n");
    printf("      SMALL MATRIX DEMONSTRATION (4 x 4)\n");
    printf("========================================\n\n");


    printf("Matrix A:\n");
    displayMatrix(A, n);


    printf("\nMatrix B:\n");
    displayMatrix(B, n);


    printf("\nTraditional Result (C_T):\n");
    displayMatrix(C_T, n);


    printf("\nStrassen Result (C_S):\n");
    displayMatrix(C_S, n);


    // =================================================
    // REQUIRED MATRIX SIZES
    // =================================================

    printf("\n========================================\n");
    printf("        REQUIRED MATRIX SIZE TESTS\n");
    printf("========================================\n");


    int sizes[] = {32, 64, 128};


    for (int test = 0; test < 3; test++)
    {
        n = sizes[test];

        // Generate A and B only once
        // Therefore both algorithms use the same matrices
        generateMatrix(A, n);
        generateMatrix(B, n);


        traditionalMultiply(A, B, C_T, n);

        printf("\nMatrix Size: %d x %d\n", n, n);
        printf("Traditional Multiplication : Completed\n");


        strassen(A, B, C_S, n);

        printf("Strassen Multiplication    : Completed\n");
    }


    printf("\nAll Q1 tests completed successfully.\n");

    return 0;
}