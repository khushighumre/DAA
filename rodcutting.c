
#include <stdio.h>

int main()
{
    int n, i, j;
    int price[100], dp[100];

    printf("Enter rod length: ");
    scanf("%d", &n);

    printf("Enter prices for each length:\n");

    for(i = 1; i <= n; i++)
        scanf("%d", &price[i]);

    dp[0] = 0;

    for(i = 1; i <= n; i++)
    {
        dp[i] = 0;

        for(j = 1; j <= i; j++)
        {
            if(dp[i] < price[j] + dp[i - j])
                dp[i] = price[j] + dp[i - j];
        }
    }

    printf("Maximum revenue = %d\n", dp[n]);

    return 0;
}

/*
Time Complexity: Best O(n^2), Average O(n^2), Worst O(n^2)
Space Complexity: O(n) | Auxiliary Space: O(n) [dp array]
Note: Similar to Unbounded Knapsack (piece lengths can repeat), unlike 0/1 Knapsack.
*/
