
#include <stdio.h>

void mergeSort(int a[], int low, int high)
{
    if(low < high)
    {
        int mid = (low + high) / 2;
        int i, j, k;
        int b[100];

        mergeSort(a, low, mid);
        mergeSort(a, mid + 1, high);

        i = low;
        j = mid + 1;
        k = low;

        while(i <= mid && j <= high)
        {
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
    int a[100], n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    mergeSort(a, 0, n - 1);

    printf("Sorted array: ");
    for(i = 0; i < n; i++)
        printf("%d ", a[i]);

    return 0;
}
