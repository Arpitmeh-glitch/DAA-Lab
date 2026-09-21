#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#define MAX 100
long long m[MAX][MAX];
int s[MAX][MAX];
/* Matrix Chain Multiplication using Dynamic Programming */
long long matrixChainOrder(int p[], int n)
{
int i, j, k, len;
long long q;
// Cost of multiplying one matrix is 0
for (i = 1; i <= n; i++)
m[i][i] = 0;
// len = length of matrix chain
for (len = 2; len <= n; len++)
{
for (i = 1; i <= n - len + 1; i++)
{
j = i + len - 1;
m[i][j] = LLONG_MAX;
for (k = i; k < j; k++)
{
q = m[i][k]
+ m[k + 1][j]
+ (long long)p[i - 1] * p[k] * p[j];
if (q < m[i][j])
{
m[i][j] = q;
s[i][j] = k;
}
}
}
}
return m[1][n];
}
/* Print optimal parenthesization */
void printOptimal(int i, int j)
{
if (i == j)
{
printf("A%d", i);
return;
}
printf("(");
printOptimal(i, s[i][j]);
printOptimal(s[i][j] + 1, j);
printf(")");
}
/* Left-to-right multiplication cost
(((A1 A2) A3) A4) ... */
long long leftToRightCost(int p[], int n)
{
long long cost = 0;
for (int i = 1; i < n; i++)
{
cost += (long long)p[0] * p[i] * p[i + 1];
}
return cost;
}
/* Right-to-left multiplication cost
A1(A2(A3 ... An)) */
long long rightToLeftCost(int p[], int n)
{
long long cost = 0;
for (int i = n - 1; i >= 1; i--)
{
cost += (long long)p[i - 1] * p[i] * p[n];
}
return cost;
}
/* Random parenthesization cost */
long long randomCost(int p[], int i, int j)
{
if (i == j)
return 0;
// Random split between i and j-1
int k = i + rand() % (j - i);
long long left = randomCost(p, i, k);
long long right = randomCost(p, k + 1, j);
long long multiply =
(long long)p[i - 1] * p[k] * p[j];
return left + right + multiply;
}
int main()
{
int n;
int p[MAX];
srand(time(NULL));
printf("Enter number of matrices: ");
scanf("%d", &n);
if (n <= 0 || n >= MAX)
{
printf("Invalid number of matrices.\n");
return 1;
}
printf("Enter %d dimensions:\n", n + 1);
for (int i = 0; i <= n; i++)
{
scanf("%d", &p[i]);
if (p[i] <= 0)
{
printf("Dimensions must be positive.\n");
return 1;
}
}
long long optimalCost = matrixChainOrder(p, n);
long long leftCost = leftToRightCost(p, n);
long long rightCost = rightToLeftCost(p, n);
long long randCost = randomCost(p, 1, n);
printf("\n----------------------------------------\n");
printf("MATRIX CHAIN MULTIPLICATION\n");
printf("----------------------------------------\n");
printf("\nOptimal Parenthesization: ");
printOptimal(1, n);
printf("\n\nMinimum Scalar Multiplications: %lld\n",
optimalCost);
printf("\nComparison of Costs:\n");
printf("----------------------------------------\n");
printf("DP Optimal : %lld\n", optimalCost);
printf("Left-to-Right : %lld\n", leftCost);
printf("Right-to-Left : %lld\n", rightCost);
printf("Random : %lld\n", randCost);
printf("----------------------------------------\n");
return 0;
}
