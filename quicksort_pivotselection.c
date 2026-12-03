
#include <stdio.h>
#include <time.h>

void quickSort(int a[], int low, int high, int choice, int *comparisons)
{
    if(low < high)
    {
        int pivotIndex, pivot, i, j, temp;

        if(choice == 1)
            pivotIndex = low;
        else if(choice == 2)
            pivotIndex = high;
        else
            pivotIndex = (low + high) / 2;

        temp = a[pivotIndex];
        a[pivotIndex] = a[high];
        a[high] = temp;

        pivot = a[high];
        i = low - 1;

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

        quickSort(a, low, pi - 1, choice, comparisons);
        quickSort(a, pi + 1, high, choice, comparisons);
    }
}

int main()
{
    int a[100], copy[100], n, i;
    const char *names[] = {"First Pivot", "Last Pivot", "Middle Pivot"};

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("\nPivot Strategy Comparison:\n");
    for(int choice = 1; choice <= 3; choice++)
    {
        for(i = 0; i < n; i++)
            copy[i] = a[i];

        int cmp = 0;
        clock_t start = clock();
        quickSort(copy, 0, n - 1, choice, &cmp);
        clock_t end = clock();

        printf("%s -> Comparisons: %d, Time: %f s\n",
               names[choice - 1], cmp, ((double)(end - start)) / CLOCKS_PER_SEC);
    }

    printf("\nSorted array: ");
    for(i = 0; i < n; i++)
        printf("%d ", copy[i]);

    return 0;
}

/*
Time Complexity: Best O(n log n), Average O(n log n), Worst O(n^2)
Space Complexity: O(n) | Auxiliary Space: O(log n) avg, O(n) worst [recursion stack]
Note: Middle/random pivot avoids O(n^2) worst case on sorted arrays unlike first/last pivot.
*/
