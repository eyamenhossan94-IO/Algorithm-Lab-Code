/*
   Part 6: Merge Sort (small to big, or big to small)
   Split the array into two halves, sort each half the same way,
   then merge the two sorted halves into one sorted part.
*/

#include <stdio.h>

#define MAX 1000

int choice;         // 1 = ascending, 2 = descending
int temp[MAX];      // extra space used while merging


// sorts arr from index left to index right
void mergeSort(int arr[], int left, int right)
{
    int mid, i, j, k;
    int takeLeft;       // should the next number come from the left half?

    // 0 or 1 element is already sorted
    if (left >= right)
        return;

    mid = left + (right - left) / 2;

    // sort both halves first
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);

    // now merge them
    i = left;           // points to the left half
    j = mid + 1;        // points to the right half
    k = left;           // points to the next free spot in temp

    while (i <= mid && j <= right)
    {
        if (choice == 1)
            takeLeft = (arr[i] <= arr[j]);      // ascending: smaller first
        else
            takeLeft = (arr[i] >= arr[j]);      // descending: bigger first

        if (takeLeft)
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }

    // one half is finished, copy whatever is left in the other half
    while (i <= mid)
        temp[k++] = arr[i++];

    while (j <= right)
        temp[k++] = arr[j++];

    // copy the merged part back into arr
    for (k = left; k <= right; k++)
        arr[k] = temp[k];
}


int main()
{
    int arr[MAX];
    int n, i;

    // ----- ask which order the user wants -----
    printf("\n--- Order Menu ---\n");
    printf("1. Ascending\n");
    printf("2. Descending\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice != 1 && choice != 2)
    {
        printf("Invalid choice!\n");
        return 0;
    }

    // ----- take the numbers from the user -----
    printf("Enter number of elements (0-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX)
    {
        printf("Invalid element count.\n");
        return 1;
    }

    printf("Enter %d elements:\n", n);

    for (i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    // ----- sort -----
    mergeSort(arr, 0, n - 1);

    // ----- print the result -----
    printf("Sorted array: ");

    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n");

    return 0;
}
