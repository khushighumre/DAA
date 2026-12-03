
#include <stdio.h>
#include <time.h>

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

    clock_t start, end;

    start = clock();
    printf("Recursive: ");
    for(int i = 0; i < n; i++)
        printf("%d ", fibonacciRecursive(i));
    end = clock();
    double recTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\n");

    start = clock();
    fibonacciDP(n);
    end = clock();
    double dpTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\n\nComparison:\n");
    printf("Recursive -> Time: %f s (O(2^n)), Space: O(n) call stack\n", recTime);
    printf("DP        -> Time: %f s (O(n)),   Space: O(n) array\n", dpTime);

    return 0;
}

/*
Time Complexity: Recursive O(2^n) | DP Best/Avg/Worst O(n)
Space / Auxiliary Space: Recursive O(n) [call stack] | DP O(n) [dp array; O(1) possible]
Note: DP stores results to avoid recomputing overlapping subproblems in recursion.
*/
