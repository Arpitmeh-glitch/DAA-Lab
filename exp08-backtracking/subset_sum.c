#include <stdio.h>
#include <stdlib.h>
int a[50], chosen[50];
int n, target;
int solutions = 0;
long long calls = 0;
int compare(const void *x, const void *y) {
return (*(int *)x - *(int *)y);
}
void subsetSum(int sum, int index, int count, int remaining) {
calls++;
if (sum == target) {
solutions++;
printf("{ ");
for (int i = 0; i < count; i++)
printf("%d ", chosen[i]);
printf("}\n");
return;
}
if (index == n)
return;
if (sum + a[index] > target ||
sum + remaining < target)
return;
chosen[count] = a[index];
subsetSum(sum + a[index],
index + 1,
count + 1,
remaining - a[index]);
subsetSum(sum,
index + 1,
count,
remaining - a[index]);
}
int main() {
printf("Enter number of elements: ");
scanf("%d", &n);
printf("Enter elements: ");
for (int i = 0; i < n; i++)
scanf("%d", &a[i]);
printf("Enter target: ");
scanf("%d", &target);
qsort(a, n, sizeof(int), compare);
int total = 0;
for (int i = 0; i < n; i++)
total += a[i];
printf("\nSubsets:\n");
subsetSum(0, 0, 0, total);
if (solutions == 0)
printf("No solution exists.\n");
printf("Solutions = %d\n", solutions);
printf("Recursive calls = %lld\n", calls);
return 0;
}
