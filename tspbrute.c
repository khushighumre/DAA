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




// I implemented the Travelling Salesman Problem using **Dynamic Programming with Bitmasking and Memoization**.

// 1. First, I take the number of cities and the cost matrix as input. The cost matrix stores the travelling cost between every pair of cities.

// 2. I use a DP table `dp[mask][pos]` to store the minimum remaining travelling cost for each state, where `mask` represents the visited cities and `pos` represents the current city.

// 3. I use **bitmasking** to track visited cities. Each bit represents one city. A bit value of 1 means visited, and 0 means not visited.

// 4. Initially, I set `mask = 1` and `pos = 0`, because the salesman starts from City 1.

// 5. In the recursive `tsp()` function, I check whether all cities have been visited. If yes, I return the cost of travelling back to City 1.

// 6. Otherwise, I check all unvisited cities, mark the selected city as visited using bitwise OR, and recursively calculate the remaining travelling cost.

// 7. I add the current travelling cost to the recursive result and use the `min()` function to select the minimum-cost route.

// 8. I store the calculated result in the DP table so that the same state is not calculated again. This is called memoization.

// 9. Finally, I reconstruct and print the optimal route using the DP table.

// The time complexity is **O(n² × 2ⁿ)** and the space complexity is **O(n × 2ⁿ)**.




// brute
// First, I take the number of cities and the cost matrix as input.

// Then, I start the journey from City 1 and mark it as visited.

// Using a recursive function, I try visiting every unvisited city one by one and calculate the travelling cost.

// Whenever I visit a city, I mark it as visited and make a recursive call to explore the next city.

// Once all cities are visited, I add the cost of returning to the starting city.

// I compare the total cost of each possible route and update the minimum cost whenever I find a smaller one.

// After exploring a route, I unmark the city using backtracking so that I can explore other possible routes.

// Finally, I display the minimum travelling cost.

// This way, I explore all possible routes and find the one with the minimum cost.