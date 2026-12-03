
#include <stdio.h>

int main()
{
    int n, W, weight[100], profit[100];
    int dp[101][101], selected[100] = {0};

    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter weights: ");
    for(int i = 0; i < n; i++)
        scanf("%d", &weight[i]);

    printf("Enter profits: ");
    for(int i = 0; i < n; i++)
        scanf("%d", &profit[i]);

    printf("Enter knapsack capacity: ");
    scanf("%d", &W);

    if(n < 1 || n > 100 || W < 0 || W > 100)
    {
        printf("Invalid input");
        return 0;
    }

    for(int i = 0; i <= n; i++)
    {
        for(int w = 0; w <= W; w++)
        {
            if(i == 0 || w == 0)
                dp[i][w] = 0;

            else if(weight[i - 1] <= w)
            {
                int include = profit[i - 1] + dp[i - 1][w - weight[i - 1]];
                int exclude = dp[i - 1][w];

                dp[i][w] = (include > exclude) ? include : exclude;
            }
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    printf("\nMaximum Profit = %d\n", dp[n][W]);

    int w = W;

    for(int i = n; i > 0; i--)
    {
        if(dp[i][w] != dp[i - 1][w])
        {
            selected[i - 1] = 1;
            w -= weight[i - 1];
        }
    }

    printf("Selected Items: ");
    for(int i = 0; i < n; i++)
    {
        if(selected[i])
            printf("%d ", i + 1);
    }

    return 0;
}

/*
Time Complexity: Best O(n * W), Average O(n * W), Worst O(n * W)
Space Complexity: O(n * W) | Auxiliary Space: O(n * W) [dp table]
Note: Knapsack maximizes value within capacity W; 0/1 takes whole items (needs DP), unlike Fractional Knapsack (allows splitting, solved by Greedy).
*/
