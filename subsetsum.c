
#include <stdio.h>

int main()
{
    int n, target, i, j;
    int a[100], dp[100][100];

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("Enter target sum: ");
    scanf("%d", &target);

    for(i = 0; i <= n; i++)
    {
        for(j = 0; j <= target; j++)
        {
            if(j == 0)
                dp[i][j] = 1;
            else if(i == 0)
                dp[i][j] = 0;
            else if(a[i - 1] <= j)
                dp[i][j] = dp[i - 1][j] ||
                           dp[i - 1][j - a[i - 1]];
            else
                dp[i][j] = dp[i - 1][j];
        }
    }

    if(dp[n][target])
        printf("Subset with given sum exists\n");
    else
        printf("Subset with given sum does not exist\n");

    return 0;
}

/*
Time Complexity: Best O(n * target), Average O(n * target), Worst O(n * target) [pseudo-polynomial]
Space Complexity: O(n * target) | Auxiliary Space: O(n * target) [dp table; O(target) with 1D DP]
Note: Special case of 0/1 Knapsack decision; DP avoids O(2^n) backtracking for moderate target.
*/
