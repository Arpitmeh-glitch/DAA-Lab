#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#define MAX 20
int N;
int queen[MAX];
int usedCol[MAX];
int diag1[2 * MAX];
int diag2[2 * MAX];
long long naiveCalls;
long long optimizedCalls;
long long naiveSolutions;
long long optimizedSolutions;
int safeNaive(int row, int col) {
for (int r = 0; r < row; r++) {
int oldCol = queen[r];
if (oldCol == col)
return 0;
if (abs(row-r) == abs(col-oldCol))
return 0;
}
return 1;
}
void naiveSolve(int row) {
naiveCalls++;
if (row == N) {
naiveSolutions++;
return;
}
for (int col = 0; col < N; col++) {
if (safeNaive(row, col)) {
queen[row] = col;
naiveSolve(row + 1);
}
}
}
void optimizedSolve(int row) {
optimizedCalls++;
if (row == N) {
optimizedSolutions++;
return;
}
for (int col = 0; col < N; col++) {
if (usedCol[col] ||
diag1[row + col] ||
diag2[row-col+N-1])
continue;
usedCol[col] = 1;
diag1[row + col] = 1;
diag2[row-col+N-1] = 1;
optimizedSolve(row + 1);
usedCol[col] = 0;
diag1[row + col] = 0;
diag2[row-col+N-1] = 0;
}
}
int main() {
int tests[] = {4, 8, 10, 12};
for (int i = 0; i < 4; i++) {
N = tests[i];
naiveCalls = 0;
naiveSolutions = 0;
clock_t start = clock();
naiveSolve(0);
clock_t end = clock();
double naiveTime =
1000.0 * (end-start) / CLOCKS_PER_SEC;
optimizedCalls = 0;
optimizedSolutions = 0;
memset(usedCol, 0, sizeof(usedCol));
memset(diag1, 0, sizeof(diag1));
memset(diag2, 0, sizeof(diag2));
start = clock();
optimizedSolve(0);
end = clock();
double optimizedTime =
1000.0 * (end-start) / CLOCKS_PER_SEC;
printf("\nN = %d\n", N);
printf("Solutions = %lld\n", optimizedSolutions);
printf("Recursive calls = %lld\n", optimizedCalls);
printf("Naive time = %.3f ms\n", naiveTime);
printf("Optimized time = %.3f ms\n", optimizedTime);
}
return 0;
}
