/*
   Part 1: Linear Search
   Check the elements one by one until we find the key.
*/

#include <stdio.h>

#define MAX 1000


int main()
{
    int arr[MAX];
    int n, key, i;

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

    // ----- look at each element one by one -----
    for (i = 0; i < n; i++)
    {
        if (arr[i] == key)
        {
            printf("Found at index %d\n", i);
            return 0;       // found it, we can stop here
        }
    }

    // we checked everything and nothing matched
    printf("Not found\n");

    return 0;
}
