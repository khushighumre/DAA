
#include <stdio.h>
#include <time.h>

void bubbleSort(int a[], int n, int *comparisons, int *swaps)
{
    int i, j, temp;
    *comparisons = 0;
    *swaps = 0;

    for(i = 0; i < n - 1; i++)
    {
        for(j = 0; j < n - i - 1; j++)
        {
            (*comparisons)++;
            if(a[j] > a[j + 1])
            {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                (*swaps)++;
            }
        }
    }
}

int main()
{
    int a[100], test[1000], n, i;
    int comparisons, swaps;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    bubbleSort(a, n, &comparisons, &swaps);

    printf("Sorted array: ");
    for(i = 0; i < n; i++)
        printf("%d ", a[i]);

    int sizes[] = {100, 500, 1000};
    printf("\n\nComplexity Analysis for Different Input Sizes:\n");
    printf("Size\tComparisons\tSwaps\t\tTime (s)\n");

    for(int s = 0; s < 3; s++)
    {
        int sz = sizes[s];
        for(i = 0; i < sz; i++)
            test[i] = sz - i;

        clock_t start = clock();
        bubbleSort(test, sz, &comparisons, &swaps);
        clock_t end = clock();

        printf("%d\t%d\t\t%d\t\t%f\n", sz, comparisons, swaps,
               ((double)(end - start)) / CLOCKS_PER_SEC);
    }

    printf("\nTime Complexity: O(n^2) | Space Complexity: O(1)\n");

    return 0;
}

/*
Time Complexity: Best O(n^2) [O(n) with early-exit flag], Average O(n^2), Worst O(n^2)
Space Complexity: O(n) | Auxiliary Space: O(1)
Note: Stable in-place sort; generally slower than Insertion Sort due to more swaps.
*/
