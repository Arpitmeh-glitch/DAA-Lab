#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX 30
int a[MAX], n, target;
long long bruteNodes, backNodes;
int cmp(const void *x, const void *y) {
return (*(int *)x - *(int *)y);
}
void bruteForce() {
bruteNodes = 0;
long long total = 1LL << n;
for (long long mask = 0; mask < total; mask++) {
int sum = 0;
bruteNodes++;
for (int i = 0; i < n; i++) {
if (mask & (1LL << i))
sum += a[i];
}
}
}
void backtrack(int sum, int index, int remaining) {
backNodes++;
if (sum == target)
return;
if (index == n)
return;
if (sum + a[index] > target ||
sum + remaining < target)
return;
backtrack(sum + a[index],
index + 1,
remaining - a[index]);
backtrack(sum,
index + 1,
remaining - a[index]);
}
int main() {
int sizes[] = {10, 15, 20, 25};
srand(42);
printf("n\tBrute(ms)\tBack(ms)\tBrute Nodes\tBack Nodes\n");
for (int t = 0; t < 4; t++) {
n = sizes[t];
int totalSum = 0;
for (int i = 0; i < n; i++) {
a[i] = rand() % 50 + 1;
totalSum += a[i];
}
target = totalSum / 2;
qsort(a, n, sizeof(int), cmp);
clock_t start, end;
start = clock();
bruteForce();
end = clock();
double bruteTime =
1000.0 * (end - start) / CLOCKS_PER_SEC;
backNodes = 0;
start = clock();
backtrack(0, 0, totalSum);
end = clock();
double backTime =
1000.0 * (end - start) / CLOCKS_PER_SEC;
printf("%d\t%.3f\t%.3f\t%lld\t%lld\n",
n, bruteTime, backTime,
bruteNodes, backNodes);
}
return 0;
}
