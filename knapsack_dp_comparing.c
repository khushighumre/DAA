
#include <stdio.h>

int main()
{
    int n, t, W;
    int weight[100], profit[100];
    int dp[101][101];

    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter weights: ");
    for(int i = 0; i < n; i++)
        scanf("%d", &weight[i]);

    printf("Enter profits: ");
    for(int i = 0; i < n; i++)
        scanf("%d", &profit[i]);

    printf("Enter number of test cases: ");
    scanf("%d", &t);

    for(int test = 1; test <= t; test++)
    {
        printf("\nEnter capacity for test case %d: ", test);
        scanf("%d", &W);

        if(W < 0 || W > 100)
        {
            printf("Invalid capacity\n");
            continue;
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

        printf("Maximum Profit = %d\n", dp[n][W]);
    }

    return 0;
}

/*
Time Complexity: Best O(t * n * W), Average O(t * n * W), Worst O(t * n * W)
Space Complexity: O(n * W) | Auxiliary Space: O(n * W) [dp table]
Note: Unlike Fractional Knapsack (Greedy), 0/1 Knapsack requires DP because items cannot be split.
*/
