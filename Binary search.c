/*
   Part 7: Binary Search
   Binary search only works on a sorted array, so we sort it first
   (bubble sort, small to big). Then we check the middle element
   and throw away half of the array each step.
   Note: the index we print is the index AFTER sorting.
*/

#include <stdio.h>

#define MAX 1000


int main()
{
    int arr[MAX];
    int n, key, i, j, temp;
    int low, high, mid;

    // ----- take the numbers from the user -----
    printf("Enter number of elements (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
    {
        printf("Invalid element count.\n");
        return 1;
    }

    printf("Enter %d elements:\n", n);

    for (i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("Enter element to search: ");
    scanf("%d", &key);

    // ----- sort first (small to big) -----
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            // if two neighbours are in the wrong order, swap them
            if (arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // ----- binary search -----
    low = 0;
    high = n - 1;

    while (low <= high)
    {
        mid = low + (high - low) / 2;

        if (arr[mid] == key)
        {
            printf("Found at index %d\n", mid);
            return 0;           // found it, we can stop here
        }
        else if (arr[mid] < key)
            low = mid + 1;      // key is on the right side
        else
            high = mid - 1;     // key is on the left side
    }

    // the search area became empty, so the key is not there
    printf("Not found\n");

    return 0;
}

