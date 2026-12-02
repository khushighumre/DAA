
#include <stdio.h>

int binarySearchIterative(int a[], int n, int key)
{
    int low = 0, high = n - 1, mid;

    while(low <= high)
    {
        mid = (low + high) / 2;

        if(a[mid] == key)
            return mid;
        else if(a[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

int binarySearchRecursive(int a[], int low, int high, int key)
{
    if(low > high)
        return -1;

    int mid = (low + high) / 2;

    if(a[mid] == key)
        return mid;
    else if(a[mid] < key)
        return binarySearchRecursive(a, mid + 1, high, key);
    else
        return binarySearchRecursive(a, low, mid - 1, key);
}

int main()
{
    int a[100], n, key, i, result;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter sorted elements: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("Enter element to search: ");
    scanf("%d", &key);

    result = binarySearchIterative(a, n, key);

    if(result != -1)
        printf("Iterative: Element found at index %d\n", result);
    else
        printf("Iterative: Element not found\n");

    result = binarySearchRecursive(a, 0, n - 1, key);

    if(result != -1)
        printf("Recursive: Element found at index %d\n", result);
    else
        printf("Recursive: Element not found\n");

    return 0;
}
