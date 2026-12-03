/*
   Part 2: Bubble Sort (small to big, or big to small)
   Compare two neighbours and swap them if they are in the
   wrong order. Keep doing this until the array is sorted.
*/

#include <stdio.h>

#define MAX 1000


int main()
{
    int arr[MAX];
    int n, i, j, temp, choice;
    int wrongOrder;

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

    // ----- bubble sort -----
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            // are these two neighbours in the wrong order?
            if (choice == 1)
                wrongOrder = (arr[j] > arr[j + 1]);     // ascending: left is bigger
            else
                wrongOrder = (arr[j] < arr[j + 1]);     // descending: left is smaller

            // if yes, swap them
            if (wrongOrder)
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // ----- print the result -----
    printf("Sorted array: ");

    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n");

    return 0;
}
