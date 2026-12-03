
#include <stdio.h>

int graph[10][10], color[10], n, m;

int isSafe(int v, int c)
{
    int i;

    for(i = 0; i < n; i++)
    {
        if(graph[v][i] == 1 && color[i] == c)
            return 0;
    }

    return 1;
}

int solve(int v)
{
    int c, i;

    if(v == n)
        return 1;

    for(c = 1; c <= m; c++)
    {
        if(isSafe(v, c))
        {
            color[v] = c;

            if(solve(v + 1))
                return 1;

            color[v] = 0;
        }
    }

    return 0;
}

int main()
{
    int i, j;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of colors: ");
    scanf("%d", &m);

    printf("Enter adjacency matrix:\n");

    for(i = 0; i < n; i++)
        for(j = 0; j < n; j++)
            scanf("%d", &graph[i][j]);

    if(solve(0))
    {
        printf("\nColor assignment:\n");

        for(i = 0; i < n; i++)
            printf("Vertex %d = Color %d\n", i, color[i]);
    }
    else
    {
        printf("Coloring not possible\n");
    }

    return 0;
}

/*
Time Complexity: Best O(n^2), Average O(m^n), Worst O(m^n) [NP-complete backtracking]
Space Complexity: O(n^2) | Auxiliary Space: O(n) [color array + call stack]
Note: Assigns <= m colors so adjacent nodes differ, stopping at the first valid coloring.
*/
