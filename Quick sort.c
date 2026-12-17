/*
   Part 5: Quick Sort (small to big, or big to small)
   Pick the last element as the pivot, move the elements that
   belong before it to its left, then sort the left side and
   the right side the same way.
*/

#include <stdio.h>

#define MAX 1000

int choice;     // 1 = ascending, 2 = descending


// sorts arr from index low to index high
void quickSort(int arr[], int low, int high)
{
    int pivot, i, j, temp;
    int goesLeft;       // should arr[j] go on the left side of the pivot?

    // 0 or 1 element is already sorted
    if (low >= high)
        return;

    pivot = arr[high];      // last element is the pivot
    i = low - 1;            // i = end of the "left side" so far

    for (j = low; j < high; j++)
    {
        if (choice == 1)
            goesLeft = (arr[j] <= pivot);   // ascending: smaller goes left
        else
            goesLeft = (arr[j] >= pivot);   // descending: bigger goes left

        if (goesLeft)
        {
            i++;

            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    // put the pivot right after the left side
    temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    // the pivot is in its final place, now sort both sides
    quickSort(arr, low, i);
    quickSort(arr, i + 2, high);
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
    quickSort(arr, 0, n - 1);

    // ----- print the result -----
    printf("Sorted array: ");

    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n");

    return 0;
}
