#include <iostream>
using namespace std;

void findMinMax(int a[], int low, int high, int &min, int &max)
{
    int mid, min1, max1, min2, max2;

    if(low == high)
    {
        min = max = a[low];
        return;
    }

    if(high == low + 1)
    {
        if(a[low] < a[high])
        {
            min = a[low];
            max = a[high];
        }
        else
        {
            min = a[high];
            max = a[low];
        }
        return;
    }

    mid = (low + high) / 2;

    findMinMax(a, low, mid, min1, max1);
    findMinMax(a, mid + 1, high, min2, max2);

    min = (min1 < min2) ? min1 : min2;
    max = (max1 > max2) ? max1 : max2;
}

int main()
{
    int a[100], n, min, max;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter elements: ";
    for(int i = 0; i < n; i++)
        cin >> a[i];

    findMinMax(a, 0, n - 1, min, max);

    cout << "Minimum element = " << min << endl;
    cout << "Maximum element = " << max << endl;

    return 0;
}





// in c
// #include <stdio.h>

// void findMinMax(int a[], int low, int high, int *min, int *max)
// {
//     int mid, min1, max1, min2, max2;

//     if (low == high)
//     {
//         *min = *max = a[low];
//         return;
//     }

//     if (high == low + 1)
//     {
//         if (a[low] < a[high])
//         {
//             *min = a[low];
//             *max = a[high];
//         }
//         else
//         {
//             *min = a[high];
//             *max = a[low];
//         }
//         return;
//     }

//     mid = (low + high) / 2;

//     findMinMax(a, low, mid, &min1, &max1);
//     findMinMax(a, mid + 1, high, &min2, &max2);

//     *min = (min1 < min2) ? min1 : min2;
//     *max = (max1 > max2) ? max1 : max2;
// }

// int main()
// {
//     int a[100], n, min, max;

//     printf("Enter number of elements: ");
//     scanf("%d", &n);

//     printf("Enter elements: ");
//     for (int i = 0; i < n; i++)
//         scanf("%d", &a[i]);

//     findMinMax(a, 0, n - 1, &min, &max);

//     printf("Minimum element = %d\n", min);
//     printf("Maximum element = %d\n", max);

//     return 0;
// }