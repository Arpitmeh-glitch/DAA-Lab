#include <stdio.h>
typedef struct {
int id;
int start;
int finish;
} Activity;
int main() {
int n;
printf("=== TASK 1: Activity Selection (Pre-sorted by Finish Time) ===\n");
printf("Enter number of activities: ");
scanf("%d", &n);
Activity a[n];
printf("Enter activities as: ID StartTime FinishTime\n");
printf("(Ensure they are already given in non-decreasing order of finish time)\n");
for (int i = 0; i < n; i++) {
printf("Activity %d: ", i + 1);
scanf("%d %d %d", &a[i].id, &a[i].start, &a[i].finish);
}
// Display input
printf("\nInput Activities (assumed sorted by finish time):\n");
for (int i = 0; i < n; i++) {
printf("ID=%d Start=%d Finish=%d\n",
a[i].id, a[i].start, a[i].finish);
}
// Greedy selection
printf("\nSelection Order:\n");
int lastFinish = a[0].finish;
int count = 1;
printf("Activity %d (Start=%d, Finish=%d) --> SELECTED\n",
a[0].id, a[0].start, a[0].finish);
for (int i = 1; i < n; i++) {
if (a[i].start >= lastFinish) {
printf("Activity %d (Start=%d, Finish=%d) --> SELECTED\n",
a[i].id, a[i].start, a[i].finish);
lastFinish = a[i].finish;
count++;
}
}
printf("\nTotal number of activities selected = %d\n", count);
return 0;
}
