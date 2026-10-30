#include <stdio.h>
#include <string.h>
#define MAX 20
int N;
int queen[MAX];
int usedCol[MAX];
int diag1[2 * MAX];
int diag2[2 * MAX];
long long solutions = 0;
int printed = 0;
void printBoard() {
for (int r = 0; r < N; r++) {
for (int c = 0; c < N; c++) {
if (queen[r] == c)
printf("Q ");
else
printf(". ");
}
printf("\n");
}
}
void solve(int row) {
if (row == N) {
solutions++;
if (!printed) {
printBoard();
printed = 1;
}
return;
}
for (int col = 0; col < N; col++) {
if (usedCol[col] ||
diag1[row + col] ||
diag2[row - col + N - 1])
continue;
queen[row] = col;
usedCol[col] = 1;
diag1[row + col] = 1;
diag2[row - col + N - 1] = 1;
solve(row + 1);
usedCol[col] = 0;
diag1[row + col] = 0;
diag2[row - col + N - 1] = 0;
}
}
int main() {
printf("Enter N: ");
scanf("%d", &N);
memset(usedCol, 0, sizeof(usedCol));
memset(diag1, 0, sizeof(diag1));
memset(diag2, 0, sizeof(diag2));
solve(0);
if (solutions == 0)
printf("No solution exists for N = %d\n", N);
else
printf("Total solutions = %lld\n", solutions);
return 0;
}
