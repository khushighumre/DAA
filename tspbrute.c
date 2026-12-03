#include <stdio.h>
#include <time.h>

#define MAX 15
#define INF 1000000000

int cost[MAX][MAX];
int n;

// DP table.
int dp[1 << MAX][MAX];

// Brute Force variables.
int visited[MAX];
int bruteMinCost = INF;


// Function to find the smaller of two numbers.
int min(int a, int b)
{
    return (a < b) ? a : b;
}


// BRUTE FORCE METHOD

void bruteForce(int pos, int count, int currentCost)
{
    // If all cities are visited, return to City 1.
    if (count == n)
    {
        int totalCost = currentCost + cost[pos][0];

        if (totalCost < bruteMinCost)
            bruteMinCost = totalCost;

        return;
    }

    // Try every unvisited city.
    for (int city = 0; city < n; city++)
    {
        if (!visited[city])
        {
            visited[city] = 1;

            bruteForce(city, count + 1,
                       currentCost + cost[pos][city]);

            // Backtracking.
            visited[city] = 0;
        }
    }
}


// DYNAMIC PROGRAMMING METHOD

int tsp(int mask, int pos)
{
    // Check whether all cities have been visited.
    if (mask == (1 << n) - 1)
    {
        // Return to City 1.
        return cost[pos][0];
    }

    // Check whether the answer is already calculated.
    if (dp[mask][pos] != -1)
    {
        return dp[mask][pos];
    }

    int ans = INF;

    // Check every city for an unvisited city.
    for (int city = 0; city < n; city++)
    {
        if ((mask & (1 << city)) == 0)
        {
            // Mark the selected city as visited.
            int newMask = mask | (1 << city);

            // Calculate the total travelling cost.
            int total = cost[pos][city] + tsp(newMask, city);

            // Store the minimum cost.
            ans = min(ans, total);
        }
    }

    // Store the answer in the DP table.
    dp[mask][pos] = ans;

    return ans;
}


int main()
{
    printf("Enter number of cities: ");
    scanf("%d", &n);

    if (n < 2 || n > MAX)
    {
        printf("Number of cities must be between 2 and %d.\n", MAX);
        return 0;
    }

    // Read the cost matrix.
    printf("Enter cost matrix:\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &cost[i][j]);
        }
    }

    clock_t start, end;
    double bruteTime, dpTime;


    // BRUTE FORCE EXECUTION

    for (int i = 0; i < n; i++)
        visited[i] = 0;

    visited[0] = 1;

    start = clock();

    bruteForce(0, 1, 0);

    end = clock();

    bruteTime = ((double)(end - start)) / CLOCKS_PER_SEC;


    // INITIALIZE DP TABLE

    for (int i = 0; i < (1 << n); i++)
    {
        for (int j = 0; j < n; j++)
        {
            dp[i][j] = -1;
        }
    }


    // DYNAMIC PROGRAMMING EXECUTION

    int mask = 1;

    start = clock();

    int minCost = tsp(mask, 0);

    end = clock();

    dpTime = ((double)(end - start)) / CLOCKS_PER_SEC;


    // DISPLAY RESULTS

    printf("\nBRUTE FORCE METHOD:\n");
    printf("Minimum Travelling Cost = %d\n", bruteMinCost);
    printf("Execution Time = %f seconds\n", bruteTime);


    printf("\nDYNAMIC PROGRAMMING METHOD:\n");
    printf("Minimum Travelling Cost = %d\n", minCost);
    printf("Execution Time = %f seconds\n", dpTime);


    // DISPLAY OPTIMAL TOUR USING DP

    printf("\nOptimal Tour: 1");

    int pos = 0;

    while (mask != (1 << n) - 1)
    {
        for (int city = 0; city < n; city++)
        {
            if ((mask & (1 << city)) == 0)
            {
                int newMask = mask | (1 << city);

                if (cost[pos][city] + tsp(newMask, city) == tsp(mask, pos))
                {
                    printf(" -> %d", city + 1);

                    mask = newMask;
                    pos = city;

                    break;
                }
            }
        }
    }

    // Return to City 1.
    printf(" -> 1\n");


    // COMPARE TIME COMPLEXITIES

    printf("\nTIME COMPLEXITY COMPARISON:\n");
    printf("Brute Force: O(n!)\n");
    printf("Dynamic Programming: O(n^2 * 2^n)\n");

    printf("\nSPACE COMPLEXITY:\n");
    printf("Brute Force: O(n)\n");
    printf("Dynamic Programming: O(n * 2^n)\n");

    return 0;
}

/*
Time Complexity: Brute Force Best/Avg/Worst O(n!) | DP Best/Avg/Worst O(n^2 * 2^n)
Space / Auxiliary Space: Brute Force O(n) | DP O(n * 2^n)
Note: DP trades exponential memory O(n * 2^n) to beat Brute Force's factorial O(n!) time.
*/