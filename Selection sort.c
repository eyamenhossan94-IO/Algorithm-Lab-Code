/*
   Part 3: Selection Sort (small to big, or big to small)
   Find the best element in the unsorted part (the smallest for
   ascending, the biggest for descending) and put it at the front.
   Do this again for every position.
*/

#include <stdio.h>

#define MAX 1000


int main()
{
    int arr[MAX];
    int n, i, j, temp, choice;
    int best;           // index of the best element found so far
    int better;         // is arr[j] better than arr[best]?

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
    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter %d elements:\n", n);

    for (i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    // ----- selection sort -----
    for (i = 0; i < n - 1; i++)
    {
        best = i;       // start by thinking position i is the best

        // look at the rest of the array for something better
        for (j = i + 1; j < n; j++)
        {
            if (choice == 1)
                better = (arr[j] < arr[best]);      // ascending: smaller is better
            else
                better = (arr[j] > arr[best]);      // descending: bigger is better

            if (better)
                best = j;
        }

        // put the best one at position i
        temp = arr[best];
        arr[best] = arr[i];
        arr[i] = temp;
    }

    // ----- print the result -----
    printf("Sorted array: ");

    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n");

    return 0;
}
