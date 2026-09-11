#include <stdio.h>
#include <stdlib.h>
typedef struct {
int id;
int start;
int finish;
} Activity;
int compare(const void *a, const void *b) {
Activity *x = (Activity *)a;
Activity *y = (Activity *)b;
return x->finish - y->finish;
}
int main() {
int n;
printf("Enter number of activities: ");
scanf("%d", &n);
Activity activities[n];
for (int i = 0; i < n; i++) {
printf("Enter ID, start and finish: ");
scanf("%d %d %d",
&activities[i].id,
&activities[i].start,
&activities[i].finish);
}
printf("\nBefore Sorting:\n");
for (int i = 0; i < n; i++) {
printf("A%d (%d, %d)\n",
activities[i].id,
activities[i].start,
activities[i].finish);
}
qsort(activities, n, sizeof(Activity), compare);
printf("\nAfter Sorting:\n");
for (int i = 0; i < n; i++) {
printf("A%d (%d, %d)\n",
activities[i].id,
activities[i].start,
activities[i].finish);
}
printf("\nSelected Activities: ");
printf("A%d ", activities[0].id);
int lastFinish = activities[0].finish;
int count = 1;
for (int i = 1; i < n; i++) {
if (activities[i].start >= lastFinish) {
printf("A%d ", activities[i].id);
lastFinish = activities[i].finish;
count++;
}
}
printf("\nTotal selected activities: %d\n", count);
return 0;
}