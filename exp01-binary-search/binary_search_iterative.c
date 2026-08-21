#include<stdio.h>
int binarysearch(int arr[], int size, int target) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            return mid;
            
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    int x;
    printf("Enter the number of elements in the array: ");
    scanf("%d", &x);
    int arr[x];

    printf("Enter the elements of the array in sorted order:\n");
    for (int i = 0; i < x; i++) {
        scanf("%d", &arr[i]);
    }
    int n;
    printf("Enter the number to search: ");
    scanf("%d", &n);
    int size = sizeof(arr) / sizeof(arr[0]);
    int target = n;

    int result = binarysearch(arr, size, target);
    if (result != -1) {
        printf("Element found at index: %d\n", result);
    } else {
        printf("Element not found in the array.\n");
    }
    return 0;
}