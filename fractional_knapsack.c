
#include <stdio.h>

int main()
{
    int n, W;
    float weight[100], profit[100], ratio[100];
    float totalProfit = 0;

    printf("Enter number of items: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++)
    {
        printf("Enter weight and profit: ");
        scanf("%f %f", &weight[i], &profit[i]);

        ratio[i] = profit[i] / weight[i];
    }

    printf("Enter knapsack capacity: ");
    scanf("%d", &W);

    // Sort items by ratio in descending order
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            if(ratio[i] < ratio[j])
            {
                float temp;

                temp = ratio[i];
                ratio[i] = ratio[j];
                ratio[j] = temp;

                temp = weight[i];
                weight[i] = weight[j];
                weight[j] = temp;

                temp = profit[i];
                profit[i] = profit[j];
                profit[j] = temp;
            }
        }
    }

    for(int i = 0; i < n; i++)
    {
        if(weight[i] <= W)
        {
            totalProfit += profit[i];
            W -= weight[i];
        }
        else
        {
            totalProfit += ratio[i] * W;
            W = 0;
            break;
        }
    }

    printf("Maximum profit: %.2f\n", totalProfit);

    return 0;
}
