/*
   Radix Sort (small to big, or big to small)
   Sort the numbers digit by digit, starting from the last digit
   (ones, then tens, then hundreds ...). Each round uses counting
   sort, which keeps the earlier order of equal digits.

   Negative numbers: we shift every number up by the smallest one
   so all of them become 0 or more, sort, then shift back.
   For descending we sort small to big and then reverse the array.
*/

#include <stdio.h>

#define MAX 1000


int main()
{
    int arr[MAX], out[MAX];
    int count[10];
    int n, i, d, choice, temp;
    int smallest, biggest, place;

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

    // nothing to sort
    if (n == 0)
    {
        printf("Sorted array: \n");
        return 0;
    }

    // ----- find the smallest and shift everything up -----
    smallest = arr[0];

    for (i = 1; i < n; i++)
        if (arr[i] < smallest)
            smallest = arr[i];

    for (i = 0; i < n; i++)
        arr[i] = arr[i] - smallest;

    // ----- find the biggest, it tells us how many digits we need -----
    biggest = arr[0];

    for (i = 1; i < n; i++)
        if (arr[i] > biggest)
            biggest = arr[i];

    // ----- one round for each digit place (1, 10, 100 ...) -----
    for (place = 1; biggest / place > 0; place = place * 10)
    {
        // count how many numbers have each digit (0 to 9)
        for (d = 0; d < 10; d++)
            count[d] = 0;

        for (i = 0; i < n; i++)
            count[(arr[i] / place) % 10]++;

        // make it a running total, so count[d] = where digit d ends
        for (d = 1; d < 10; d++)
            count[d] = count[d] + count[d - 1];

        // place the numbers from the back to keep equal digits in order
        for (i = n - 1; i >= 0; i--)
        {
            d = (arr[i] / place) % 10;
            count[d]--;
            out[count[d]] = arr[i];
        }

        // copy back for the next round
        for (i = 0; i < n; i++)
            arr[i] = out[i];
    }

    // ----- shift everything back down -----
    for (i = 0; i < n; i++)
        arr[i] = arr[i] + smallest;

    // ----- descending: just reverse the sorted array -----
    if (choice == 2)
    {
        for (i = 0; i < n / 2; i++)
        {
            temp = arr[i];
            arr[i] = arr[n - 1 - i];
            arr[n - 1 - i] = temp;
        }
    }

    // ----- print the result -----
    printf("Sorted array: ");

    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n");

    return 0;
}
