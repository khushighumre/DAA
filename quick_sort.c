
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void quickSort(int a[], int low, int high, int *comparisons)
{
    if(low < high)
    {
        int pivot = a[high];
        int i = low - 1, j, temp;

        for(j = low; j < high; j++)
        {
            (*comparisons)++;
            if(a[j] < pivot)
            {
                i++;

                temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
        }

        temp = a[i + 1];
        a[i + 1] = a[high];
        a[high] = temp;

        int pi = i + 1;

        quickSort(a, low, pi - 1, comparisons);
        quickSort(a, pi + 1, high, comparisons);
    }
}

int main()
{
    int a[100], arr[1000], n, i;
    int cmp = 0;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    quickSort(a, 0, n - 1, &cmp);

    printf("Sorted array: ");
    for(i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\nComparisons = %d\n", cmp);

    int size = 1000;
    srand(42);
    for(i = 0; i < size; i++)
        arr[i] = rand();

    cmp = 0;
    clock_t start = clock();
    quickSort(arr, 0, size - 1, &cmp);
    clock_t end = clock();
    printf("\nPerformance Analysis (n = %d):\n", size);
    printf("Average/Random Case -> Comparisons = %d, Time = %f s\n",
           cmp, ((double)(end - start)) / CLOCKS_PER_SEC);

    // arr is now sorted -> worst case for last-element pivot
    cmp = 0;
    start = clock();
    quickSort(arr, 0, size - 1, &cmp);
    end = clock();
    printf("Worst Case (Sorted) -> Comparisons = %d, Time = %f s\n",
           cmp, ((double)(end - start)) / CLOCKS_PER_SEC);

    return 0;
}

/*
Time Complexity: Best O(n log n), Average O(n log n), Worst O(n^2) [sorted/reverse with end pivot]
Space Complexity: O(n) | Auxiliary Space: O(log n) avg, O(n) worst [recursion stack]
Note: Faster in practice than Merge Sort (in-place, cache-friendly), though not stable.
*/
