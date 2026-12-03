#include <stdio.h>              // Header file for printf() and scanf()

#define MAX 15                  // Maximum number of cities allowed
#define INF 1000000000          // A very large value used as initial minimum cost

int cost[MAX][MAX];             // Stores the travelling cost between every pair of cities

// DP table:
// Rows = all possible combinations of visited cities
// Columns = possible current cities where the salesman can be standing
//
// Why 1 << MAX?
// 1 << MAX means 2 raised to MAX.
// For MAX = 3, there are 2^3 = 8 possible combinations:
//
// 000 = No cities visited
// 001 = City 1 visited
// 010 = City 2 visited
// 011 = Cities 1 and 2 visited
// 100 = City 3 visited
// 101 = Cities 1 and 3 visited
// 110 = Cities 2 and 3 visited
// 111 = All cities visited
//
// Therefore, we need 2^MAX rows and MAX columns.
//
// dp[mask][pos] stores the minimum remaining travelling cost
// for a particular visited-city combination (mask)
// when the salesman is currently at city pos.

int dp[1 << MAX][MAX];

int n;                          // Stores the total number of cities


// Function to find the smaller of two numbers
int min(int a, int b)
{
    return (a < b) ? a : b;     // Returns a if a is smaller, otherwise returns b
}


// Function to calculate the minimum travelling cost
int tsp(int mask, int pos)
{
    // (1 << n) calculates 2^n
    // (1 << n) - 1 gives a binary number having n ones
    //
    // Example: If n = 3, then (1 << 3) - 1 = 8 - 1 = 7
    // Binary representation of 7 is 111
    // This means all 3 cities have been visited.

    if (mask == (1 << n) - 1)
    {
        // All cities have been visited.
        // Now return from the current city to City 1 (index 0).

        return cost[pos][0];
    }

    // Check whether the answer for this mask and current position
    // has already been calculated.

    if (dp[mask][pos] != -1)
    {
        return dp[mask][pos];  // Reuse the previously calculated answer
    }

    int ans = INF;             // Initially assume the minimum cost is very large


    // Check every city to find an unvisited city
    for (int city = 0; city < n; city++)
    {
        // 1 << city creates a binary number with only that city's bit as 1.
        //
        // Example: city = 2
        // 1 << 2 = 100 in binary
        //
        // & checks whether that city's bit is already 1 or 0.
        // If the result is 0, the city has NOT been visited.

        if ((mask & (1 << city)) == 0)
        {
            // | marks the selected city as visited.
            //
            // Example:
            // Current mask = 001
            // Selected city bit = 010
            // New mask = 001 | 010 = 011
            //
            // Now Cities 1 and 2 are marked as visited.

            int newMask = mask | (1 << city);

            // Calculate the total cost:
            // 1. Cost of travelling from the current city to the next city.
            // 2. Minimum cost of visiting the remaining cities.

            int total = cost[pos][city] + tsp(newMask, city);

            // Compare the new route cost with the previous minimum cost.
            // Keep whichever value is smaller.

            ans = min(ans, total);
        }
    }

    // Store the minimum cost in the DP table so we do not
    // have to calculate the same combination again.

    dp[mask][pos] = ans;

    return ans;                 // Return the minimum travelling cost
}


int main()
{
    // Ask the user to enter the number of cities.
    printf("Enter number of cities: ");

    scanf("%d", &n);           // Read the number of cities

    // Check whether the entered number of cities is valid.
    if (n < 1 || n > MAX)
    {
        printf("Number of cities must be between 1 and %d.\n", MAX);
        return 0;              // Stop the program if input is invalid
    }

    // Read the travelling cost between all pairs of cities.
    printf("Enter cost matrix:\n");

    for (int i = 0; i < n; i++)        // Goes through each row
    {
        for (int j = 0; j < n; j++)    // Goes through each column
        {
            scanf("%d", &cost[i][j]);  // Store the cost from city i to city j
        }
    }


    // Initialize the entire DP table with -1.
    // -1 means that the answer has not been calculated yet.

    for (int i = 0; i < (1 << n); i++)
    {
        // There are 2^n possible combinations of visited cities.

        for (int j = 0; j < n; j++)
        {
            dp[i][j] = -1;     // Mark this result as not calculated
        }
    }


    // Start the journey from City 1.
    //
    // mask = 1 means binary 001 when n = 3.
    // Only City 1 (index 0) is marked as visited.
    //
    // pos = 0 means the salesman is currently at City 1.

    int mask = 1;

    // Call the TSP function to calculate the minimum travelling cost.
    int minCost = tsp(mask, 0);

    // Display the minimum travelling cost.
    printf("\nMinimum Travelling Cost = %d\n", minCost);


    // Display the optimal tour.
    // The salesman starts from City 1.

    printf("Optimal Tour: 1");

    int pos = 0;               // Current position is City 1


    // Continue until all cities have been visited.
    while (mask != (1 << n) - 1)
    {
        // Check every city to find the next city in the optimal route.
        for (int city = 0; city < n; city++)
        {
            // Check whether this city has not been visited.
            if ((mask & (1 << city)) == 0)
            {
                // Create a new mask after visiting this city.
                int newMask = mask | (1 << city);

                // Check whether travelling to this city gives
                // the same minimum cost calculated by the TSP function.

                if (cost[pos][city] + tsp(newMask, city) == tsp(mask, pos))
                {
                    // Print city + 1 because array indexing starts from 0,
                    // but we display city numbers starting from 1.

                    printf(" -> %d", city + 1);

                    // Update the mask to mark this city as visited.
                    mask = newMask;

                    // Update the current position to the new city.
                    pos = city;

                    break;     // Stop checking and move to the next step
                }
            }
        }
    }

    // After visiting all cities, return to City 1.
    printf(" -> 1\n");

    return 0;                  // End the program successfully
}

/*
Time Complexity: Best O(n^2 * 2^n), Average O(n^2 * 2^n), Worst O(n^2 * 2^n)
Space Complexity: O(n * 2^n) | Auxiliary Space: O(n * 2^n) [dp table + O(n) stack]
Note: Held-Karp DP finds the shortest Hamiltonian cycle much faster than Brute Force O(n!).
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




// brut
// First, I take the number of cities and the cost matrix as input.

// Then, I start the journey from City 1 and mark it as visited.

// Using a recursive function, I try visiting every unvisited city one by one and calculate the travelling cost.

// Whenever I visit a city, I mark it as visited and make a recursive call to explore the next city.

// Once all cities are visited, I add the cost of returning to the starting city.

// I compare the total cost of each possible route and update the minimum cost whenever I find a smaller one.

// After exploring a route, I unmark the city using backtracking so that I can explore other possible routes.

// Finally, I display the minimum travelling cost.

// This way, I explore all possible routes and find the one with the minimum cost.