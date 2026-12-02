
#include <stdio.h>

int quickSelect(int a[], int low, int high, int k)
{
    if(low <= high)
    {
        int pivot = a[high];
        int i = low - 1, temp;

        for(int j = low; j < high; j++)
        {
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

        if(pi == k - 1)
            return a[pi];

        else if(pi > k - 1)
            return quickSelect(a, low, pi - 1, k);

        else
            return quickSelect(a, pi + 1, high, k);
    }

    return -1;
}

int main()
{
    int a[100], n, k;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements: ");
    for(int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("Enter k: ");
    scanf("%d", &k);

    if(k < 1 || k > n)
    {
        printf("Invalid k");
        return 0;
    }

    int result = quickSelect(a, 0, n - 1, k);

    printf("%dth smallest element = %d", k, result);

    return 0;
}
