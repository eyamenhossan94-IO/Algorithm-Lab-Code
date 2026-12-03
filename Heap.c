/*
   Heap Sort (small to big, or big to small)
   1. Turn the array into a heap
      (max heap for ascending, min heap for descending).
   2. The top of the heap is the best element, so swap it to the
      end of the array and shrink the heap by one.
   3. Fix the heap again and repeat until the heap is empty.
*/

#include <stdio.h>

#define MAX 1000

int choice;     // 1 = ascending, 2 = descending


// pushes arr[i] down until the heap rule is true again
// size = how many elements are still inside the heap
void heapify(int arr[], int size, int i)
{
    int top, left, right, temp;
    int better;     // is the child better than the current top?

    while (1)
    {
        top = i;
        left = 2 * i + 1;       // left child
        right = 2 * i + 2;      // right child

        // check the left child
        if (left < size)
        {
            if (choice == 1)
                better = (arr[left] > arr[top]);    // ascending: bigger goes up
            else
                better = (arr[left] < arr[top]);    // descending: smaller goes up

            if (better)
                top = left;
        }

        // check the right child
        if (right < size)
        {
            if (choice == 1)
                better = (arr[right] > arr[top]);
            else
                better = (arr[right] < arr[top]);

            if (better)
                top = right;
        }

        // parent is already the best, nothing to fix
        if (top == i)
            break;

        // swap the parent with the better child, then keep going down
        temp = arr[i];
        arr[i] = arr[top];
        arr[top] = temp;

        i = top;
    }
}


int main()
{
    int arr[MAX];
    int n, i, temp;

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

    // ----- step 1: build the heap -----
    // the second half are all leaves, so start from the last parent
    for (i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    // ----- step 2 and 3: take out the top one by one -----
    for (i = n - 1; i > 0; i--)
    {
        // move the top to its final place at the end
        temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;

        // the heap is smaller by one now, fix it from the top
        heapify(arr, i, 0);
    }

    // ----- print the result -----
    printf("Sorted array: ");

    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n");

    return 0;
}
