
#include <stdio.h>

int main()
{
    int coins[100], n, amount;
    int i, count = 0;

    printf("Enter number of denominations: ");
    scanf("%d", &n);

    printf("Enter coin denominations:\n");

    for(i = 0; i < n; i++)
        scanf("%d", &coins[i]);

    // Sort denominations in descending order
    for(i = 0; i < n - 1; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            if(coins[i] < coins[j])
            {
                int temp = coins[i];
                coins[i] = coins[j];
                coins[j] = temp;
            }
        }
    }

    printf("Enter amount: ");
    scanf("%d", &amount);

    printf("\nCoins selected:\n");

    for(i = 0; i < n; i++)
    {
        while(amount >= coins[i])
        {
            amount -= coins[i];
            printf("%d ", coins[i]);
            count++;
        }
    }

    if(amount != 0)
        printf("\nExact amount cannot be formed.");
    else
        printf("\nMinimum coins = %d\n", count);

    return 0;
}

/*
Time Complexity: Best O(n^2), Average O(n^2 + amount/min_coin), Worst O(n^2 + amount/min_coin)
Space Complexity: O(n) | Auxiliary Space: O(1)
Note: Greedy works for canonical coins (e.g. {1,2,5,10}), but fails on sets like {1,3,4} for 6 where DP is optimal.
*/
