
#include <stdio.h>
#include <time.h>

int binarySearchIterative(int a[], int n, int key, int *cmp)
{
    int low = 0, high = n - 1, mid;
    *cmp = 0;

    while(low <= high)
    {
        mid = (low + high) / 2;
        (*cmp)++;

        if(a[mid] == key)
            return mid;
        else if(a[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

int binarySearchRecursive(int a[], int low, int high, int key, int *cmp)
{
    if(low > high)
        return -1;

    int mid = (low + high) / 2;
    (*cmp)++;

    if(a[mid] == key)
        return mid;
    else if(a[mid] < key)
        return binarySearchRecursive(a, mid + 1, high, key, cmp);
    else
        return binarySearchRecursive(a, low, mid - 1, key, cmp);
}

int main()
{
    int a[100], n, key, i, result, iterCmp = 0, recCmp = 0;
    clock_t start, end;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter sorted elements: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("Enter element to search: ");
    scanf("%d", &key);

    start = clock();
    for(i = 0; i < 100000; i++)
        result = binarySearchIterative(a, n, key, &iterCmp);
    end = clock();
    double iterTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    if(result != -1)
        printf("Iterative: Element found at index %d (Comparisons: %d)\n", result, iterCmp);
    else
        printf("Iterative: Element not found (Comparisons: %d)\n", iterCmp);

    start = clock();
    for(i = 0; i < 100000; i++)
    {
        recCmp = 0;
        result = binarySearchRecursive(a, 0, n - 1, key, &recCmp);
    }
    end = clock();
    double recTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    if(result != -1)
        printf("Recursive: Element found at index %d (Comparisons: %d)\n", result, recCmp);
    else
        printf("Recursive: Element not found (Comparisons: %d)\n", recCmp);

    printf("\nPerformance Comparison (100k runs):\n");
    printf("Iterative -> Time: %f s, Space: O(1)\n", iterTime);
    printf("Recursive -> Time: %f s, Space: O(log n)\n", recTime);

    return 0;
}

/*
Time Complexity: Best O(1), Average O(log n), Worst O(log n)
Space Complexity: O(n) | Auxiliary Space: Iterative O(1), Recursive O(log n) [call stack]
Note: Requires a sorted array; faster than Linear Search O(n).
*/
