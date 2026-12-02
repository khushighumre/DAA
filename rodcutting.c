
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
