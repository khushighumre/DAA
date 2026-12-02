
#include <stdio.h>

int main()
{
    int coins[100], n, amount;
    int i, count = 0;

    printf("Enter number of denominations: ");
    scanf("%d", &n);

    printf("Enter coin denominations in descending order:\n");

    for(i = 0; i < n; i++)
        scanf("%d", &coins[i]);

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
