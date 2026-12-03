/* ===================================================
   PART 4: INSERTION SORT (ascending and descending)
   Take one element at a time and insert it into its
   correct place among the elements before it.
   =================================================== */

#include <stdio.h>

#define MAX 1000


void ascInsertionSort(int arr[], int n)
{
    int i, j, key;

    for(i = 1; i < n; i++)
    {
        key = arr[i];
        j = i - 1;

        while(j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}


void desInsertionSort(int arr[], int n)
{
    int i, j, key;

    for(i = 1; i < n; i++)
    {
        key = arr[i];
        j = i - 1;

        while(j >= 0 && arr[j] < key)
        {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}


void printArray(int arr[], int n)
{
    int i;

    printf("Sorted array: ");

    for(i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");
}


int main()
{
    int arr[MAX];
    int n, i, orderChoice;

    printf("\n--- Order Menu ---\n");
    printf("1. Ascending\n");
    printf("2. Descending\n");
    printf("Enter your choice: ");
    scanf("%d", &orderChoice);

    if(orderChoice != 1 && orderChoice != 2)
    {
        printf("Invalid choice!\n");
        return 0;
    }

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter %d elements:\n", n);

    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    if(orderChoice == 1)
        ascInsertionSort(arr, n);
    else
        desInsertionSort(arr, n);

    printArray(arr, n);

    return 0;
}
