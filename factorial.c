
#include <stdio.h>
#include <time.h>

long long factorialIterative(int n)
{
    long long fact = 1;

    for(int i = 1; i <= n; i++)
        fact = fact * i;

    return fact;
}

long long factorialRecursive(int n)
{
    if(n <= 1)
        return 1;

    return n * factorialRecursive(n - 1);
}

int main()
{
    int n;

    printf("Enter a number: ");
    scanf("%d", &n);

    if(n < 0)
    {
        printf("Factorial is not defined for negative numbers.");
        return 0;
    }

    clock_t start, end;
    volatile long long iterFact = 0, recFact = 0;

    start = clock();
    for(int i = 0; i < 100000; i++)
        iterFact = factorialIterative(n);
    end = clock();
    double iterTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    start = clock();
    for(int i = 0; i < 100000; i++)
        recFact = factorialRecursive(n);
    end = clock();
    double recTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Iterative Factorial = %lld\n", iterFact);
    printf("Recursive Factorial = %lld\n", recFact);

    printf("\nComplexity Comparison:\n");
    printf("Iterative -> Time: O(n), Space: O(1), Time (100k runs): %f s\n", iterTime);
    printf("Recursive -> Time: O(n), Space: O(n), Time (100k runs): %f s\n", recTime);

    return 0;
}

/*
Time Complexity: Best O(n), Average O(n), Worst O(n) [both iterative and recursive]
Space / Auxiliary Space: Iterative O(1) | Recursive O(n) [call stack]
Note: Iterative is preferred in practice as it avoids recursion stack overhead.
*/
