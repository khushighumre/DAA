
#include <stdio.h>

void quickSort(int a[], int low, int high, int choice)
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

        quickSort(a, low, pi - 1, choice);
        quickSort(a, pi + 1, high, choice);
    }
}

int main()
{
    int a[100], n, choice, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("1. First Pivot\n2. Last Pivot\n3. Middle Pivot\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice < 1 || choice > 3)
    {
        printf("Invalid choice");
        return 0;
    }

    quickSort(a, 0, n - 1, choice);

    printf("Sorted array: ");
    for(i = 0; i < n; i++)
        printf("%d ", a[i]);

    return 0;
}
