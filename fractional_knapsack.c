
#include <stdio.h>

float knapsack01(int i, float cap, float weight[], float profit[], int n)
{
    if(i == n || cap <= 0)
        return 0;

    float exclude = knapsack01(i + 1, cap, weight, profit, n);
    if(weight[i] <= cap)
    {
        float include = profit[i] + knapsack01(i + 1, cap - weight[i], weight, profit, n);
        return (include > exclude) ? include : exclude;
    }
    return exclude;
}

int main()
{
    int n;
    float W, remW;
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
    scanf("%f", &W);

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

    remW = W;
    for(int i = 0; i < n; i++)
    {
        if(weight[i] <= remW)
        {
            totalProfit += profit[i];
            remW -= weight[i];
        }
        else
        {
            totalProfit += ratio[i] * remW;
            remW = 0;
            break;
        }
    }

    printf("Fractional Knapsack Maximum profit: %.2f\n", totalProfit);
    printf("0/1 Knapsack Maximum profit: %.2f\n", knapsack01(0, W, weight, profit, n));

    return 0;
}

/*
Time Complexity: Fractional Best/Avg/Worst O(n^2) [O(n log n) with fast sort] | 0/1 Recursive O(2^n)
Space Complexity: O(n) | Auxiliary Space: Fractional O(1), 0/1 Recursive O(n) [stack]
Note: Knapsack maximizes profit within capacity W; Fractional allows splitting items (Greedy by profit/weight works), whereas 0/1 forbids splitting (needs DP/backtracking).
*/
