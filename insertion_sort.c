
#include <stdio.h>

void insertionSort(int a[], int n, int *comparisons, int *shifts)
{
    int i, j, key;
    *comparisons = 0;
    *shifts = 0;

    for(i = 1; i < n; i++)
    {
        key = a[i];
        j = i - 1;

        while(j >= 0)
        {
            (*comparisons)++;

            if(a[j] > key)
            {
                a[j + 1] = a[j];
                (*shifts)++;
                j--;
            }
            else
                break;
        }

        a[j + 1] = key;
    }
}

int main()
{
    int a[100], rev[100], n, i;
    int comparisons, shifts;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    insertionSort(a, n, &comparisons, &shifts);

    printf("Sorted array: ");
    for(i = 0; i < n; i++)
        printf("%d ", a[i]);

    printf("\nGiven/Average Case -> Comparisons = %d, Shifts = %d", comparisons, shifts);

    insertionSort(a, n, &comparisons, &shifts);
    printf("\nBest Case (Sorted)  -> Comparisons = %d, Shifts = %d", comparisons, shifts);

    for(i = 0; i < n; i++)
        rev[i] = a[n - 1 - i];

    insertionSort(rev, n, &comparisons, &shifts);
    printf("\nWorst Case (Reverse)-> Comparisons = %d, Shifts = %d\n", comparisons, shifts);

    return 0;
}

/*
Time Complexity: Best O(n), Average O(n^2), Worst O(n^2)
Space Complexity: O(n) | Auxiliary Space: O(1)
Note: Stable and adaptive; faster than Bubble Sort on nearly sorted arrays.
*/
