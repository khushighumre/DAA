
#include <stdio.h>
#include <time.h>

// 1. Sorting Approach
int sorting(int a[], int n)
{
    int b[100], i, j, temp, count = 0;

    for(i = 0; i < n; i++)
        b[i] = a[i];

    for(i = 0; i < n - 1; i++)
    {
        for(j = 0; j < n - i - 1; j++)
        {
            if(b[j] > b[j + 1])
            {
                temp = b[j];
                b[j] = b[j + 1];
                b[j + 1] = temp;
            }
        }
    }

    int candidate = b[n / 2];

    for(i = 0; i < n; i++)
        if(a[i] == candidate)
            count++;

    return (count > n / 2) ? candidate : -1;
}

// 2. Divide and Conquer
int divideConquer(int a[], int low, int high, int *cmp)
{
    if(low == high)
        return a[low];

    int mid = (low + high) / 2;

    int left = divideConquer(a, low, mid, cmp);
    int right = divideConquer(a, mid + 1, high, cmp);

    (*cmp)++;
    if(left == right)
        return left;

    int c1 = 0, c2 = 0;

    for(int i = low; i <= high; i++)
    {
        (*cmp) += 2;
        if(a[i] == left) c1++;
        if(a[i] == right) c2++;
    }

    if(c1 > (high - low + 1) / 2)
        return left;

    if(c2 > (high - low + 1) / 2)
        return right;

    return -1;
}

// 3. Boyer-Moore Voting Algorithm
int boyerMoore(int a[], int n)
{
    int candidate = 0, votes = 0, count = 0;

    for(int i = 0; i < n; i++)
    {
        if(votes == 0)
            candidate = a[i];

        if(a[i] == candidate)
            votes++;
        else
            votes--;
    }

    for(int i = 0; i < n; i++)
        if(a[i] == candidate)
            count++;

    return (count > n / 2) ? candidate : -1;
}

// 4. Simple Counting
int simpleCounting(int a[], int n, int *cmp)
{
    int count;
    *cmp = 0;

    for(int i = 0; i < n; i++)
    {
        count = 0;

        for(int j = 0; j < n; j++)
        {
            (*cmp)++;
            if(a[i] == a[j])
                count++;
        }

        if(count > n / 2)
            return a[i];
    }

    return -1;
}

int main()
{
    int a[100], n, i, result;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    result = sorting(a, n);
    if(result != -1)
        printf("\nSorting: %d", result);
    else
        printf("\nSorting: No majority element");

    int dcCmp = 0, scCmp = 0;
    clock_t start = clock();
    result = divideConquer(a, 0, n - 1, &dcCmp);
    clock_t end = clock();
    double dcTime = ((double)(end - start)) / CLOCKS_PER_SEC;
    if(result != -1)
        printf("\nDivide and Conquer: %d", result);
    else
        printf("\nDivide and Conquer: No majority element");

    result = boyerMoore(a, n);
    if(result != -1)
        printf("\nBoyer-Moore: %d", result);
    else
        printf("\nBoyer-Moore: No majority element");

    start = clock();
    result = simpleCounting(a, n, &scCmp);
    end = clock();
    double scTime = ((double)(end - start)) / CLOCKS_PER_SEC;
    if(result != -1)
        printf("\nSimple Counting: %d", result);
    else
        printf("\nSimple Counting: No majority element");

    printf("\n\nComparison (Divide & Conquer vs Simple Counting):");
    printf("\nDivide & Conquer -> Comparisons: %d, Time: %f s, Complexity: O(n log n)", dcCmp, dcTime);
    printf("\nSimple Counting  -> Comparisons: %d, Time: %f s, Complexity: O(n^2)\n", scCmp, scTime);

    return 0;
}

/*
Time Complexity: D&C O(n log n) [Best/Avg/Worst] | Simple Counting Best O(n), Avg/Worst O(n^2) | Boyer-Moore O(n)
Space Complexity: O(n) | Auxiliary Space: D&C O(log n) [stack], Simple Counting O(1), Boyer-Moore O(1)
Note: Majority element appears > n/2 times; Boyer-Moore is optimal (O(n) time, O(1) space).
*/
