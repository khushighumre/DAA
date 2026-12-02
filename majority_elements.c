
#include <stdio.h>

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
int divideConquer(int a[], int low, int high)
{
    if(low == high)
        return a[low];

    int mid = (low + high) / 2;

    int left = divideConquer(a, low, mid);
    int right = divideConquer(a, mid + 1, high);

    if(left == right)
        return left;

    int c1 = 0, c2 = 0;

    for(int i = low; i <= high; i++)
    {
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
int simpleCounting(int a[], int n)
{
    int count;

    for(int i = 0; i < n; i++)
    {
        count = 0;

        for(int j = 0; j < n; j++)
            if(a[i] == a[j])
                count++;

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

    result = divideConquer(a, 0, n - 1);
    if(result != -1)
        printf("\nDivide and Conquer: %d", result);
    else
        printf("\nDivide and Conquer: No majority element");

    result = boyerMoore(a, n);
    if(result != -1)
        printf("\nBoyer-Moore: %d", result);
    else
        printf("\nBoyer-Moore: No majority element");

    result = simpleCounting(a, n);
    if(result != -1)
        printf("\nSimple Counting: %d", result);
    else
        printf("\nSimple Counting: No majority element");

    return 0;
}
