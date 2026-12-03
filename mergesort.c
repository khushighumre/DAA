
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int b[2000];

void mergeSort(int a[], int low, int high, int *comparisons)
{
    if(low < high)
    {
        int mid = (low + high) / 2;
        int i, j, k;

        mergeSort(a, low, mid, comparisons);
        mergeSort(a, mid + 1, high, comparisons);

        i = low;
        j = mid + 1;
        k = low;

        while(i <= mid && j <= high)
        {
            (*comparisons)++;
            if(a[i] < a[j])
                b[k++] = a[i++];
            else
                b[k++] = a[j++];
        }

        while(i <= mid)
            b[k++] = a[i++];

        while(j <= high)
            b[k++] = a[j++];

        for(i = low; i <= high; i++)
            a[i] = b[i];
    }
}

int main()
{
    int a[100], test[2000], n, i;
    int cmp = 0;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    mergeSort(a, 0, n - 1, &cmp);

    printf("Sorted array: ");
    for(i = 0; i < n; i++)
        printf("%d ", a[i]);

    int sizes[] = {100, 500, 1000, 2000};
    srand(42);
    printf("\n\nExperimental Verification of O(n log n):\n");
    printf("n\tComparisons\tComp/n\tTime (s)\n");

    for(int s = 0; s < 4; s++)
    {
        int sz = sizes[s];
        for(i = 0; i < sz; i++)
            test[i] = rand();

        cmp = 0;
        clock_t start = clock();
        mergeSort(test, 0, sz - 1, &cmp);
        clock_t end = clock();

        printf("%d\t%d\t\t%.2f\t%f\n", sz, cmp, (double)cmp / sz,
               ((double)(end - start)) / CLOCKS_PER_SEC);
    }

    return 0;
}

/*
Time Complexity: Best O(n log n), Average O(n log n), Worst O(n log n)
Space Complexity: O(n) | Auxiliary Space: O(n) [temp array + O(log n) stack]
Note: Guaranteed O(n log n) and stable, unlike Quick Sort, but needs O(n) extra space.
*/
