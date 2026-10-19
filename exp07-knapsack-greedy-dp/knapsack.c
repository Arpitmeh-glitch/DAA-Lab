#include <stdio.h>
#include <stdlib.h>
typedef struct {
int id;
int weight;
int value;
double ratio;
} Item;
int compare(const void *a, const void *b)
{
Item *item1 = (Item *)a;
Item *item2 = (Item *)b;
if (item1->ratio < item2->ratio)
return 1;
if (item1->ratio > item2->ratio)
return -1;
return item1->id - item2->id;
}
void greedyKnapsack(Item items[], int n, int capacity)
{
Item temp[n];
for (int i = 0; i < n; i++) {
temp[i] = items[i];
temp[i].ratio =
(double)temp[i].value / temp[i].weight;
}
qsort(temp, n, sizeof(Item), compare);
int totalWeight = 0;
int totalValue = 0;
int chosen[n];
int count = 0;
for (int i = 0; i < n; i++) {
if (totalWeight + temp[i].weight <= capacity) {
totalWeight += temp[i].weight;
totalValue += temp[i].value;
chosen[count++] = temp[i].id;
}
}
printf("\nGreedy Heuristic:\n");
printf("Selected item IDs: ");
if (count == 0)
printf("None");
for (int i = 0; i < count; i++)
printf("%d ", chosen[i]);
printf("\nTotal weight = %d", totalWeight);
printf("\nTotal value = %d\n", totalValue);
}
void dynamicProgramming(Item items[], int n, int capacity)
{
int dp[n + 1][capacity + 1];
for (int i = 0; i <= n; i++)
for (int c = 0; c <= capacity; c++)
dp[i][c] = 0;
for (int i = 1; i <= n; i++) {
int wt = items[i - 1].weight;
int val = items[i - 1].value;
for (int c = 0; c <= capacity; c++) {
dp[i][c] = dp[i - 1][c];
if (wt <= c) {
int include =
val + dp[i - 1][c - wt];
if (include > dp[i][c])
dp[i][c] = include;
}
}
}
int chosen[n];
int count = 0;
int c = capacity;
for (int i = n; i >= 1; i--) {
if (dp[i][c] != dp[i - 1][c]) {
chosen[count++] = items[i - 1].id;
c -= items[i - 1].weight;
}
}
int totalWeight = 0;
printf("\nDynamic Programming:\n");
printf("Selected item IDs: ");
if (count == 0)
printf("None");
for (int i = count - 1; i >= 0; i--) {
printf("%d ", chosen[i]);
int id = chosen[i];
totalWeight += items[id - 1].weight;
}
printf("\nTotal weight = %d", totalWeight);
printf("\nMaximum value = %d\n", dp[n][capacity]);
}
int main()
{
int n, capacity;
printf("Enter number of items and knapsack capacity: ");
scanf("%d %d", &n, &capacity);
Item items[n];
printf("Enter weight and value for each item:\n");
for (int i = 0; i < n; i++) {
items[i].id = i + 1;
scanf("%d %d",
&items[i].weight,
&items[i].value);
items[i].ratio =
(double)items[i].value / items[i].weight;
}
greedyKnapsack(items, n, capacity);
dynamicProgramming(items, n, capacity);
return 0;
}
