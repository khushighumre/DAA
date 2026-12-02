
#include <stdio.h>

int fibonacciRecursive(int n)
{
    if(n <= 1)
        return n;

    return fibonacciRecursive(n - 1) + fibonacciRecursive(n - 2);
}

void fibonacciDP(int n)
{
    int dp[100];

    dp[0] = 0;
    dp[1] = 1;

    for(int i = 2; i < n; i++)
        dp[i] = dp[i - 1] + dp[i - 2];

    printf("Dynamic Programming: ");
    for(int i = 0; i < n; i++)
        printf("%d ", dp[i]);
}

int main()
{
    int n;

    printf("Enter number of terms: ");
    scanf("%d", &n);

    if(n <= 0 || n > 100)
    {
        printf("Invalid input");
        return 0;
    }

    printf("Recursive: ");
    for(int i = 0; i < n; i++)
        printf("%d ", fibonacciRecursive(i));

    printf("\n");

    fibonacciDP(n);

    return 0;
}
