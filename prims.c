
#include <stdio.h>

#define INF 9999

int main()
{
    int cost[100][100], visited[100] = {0};
    int V, i, j, edges = 0;
    int min, u = -1, v = -1, totalCost = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &V);

    printf("Enter adjacency matrix:\n");

    for(i = 0; i < V; i++)
    {
        for(j = 0; j < V; j++)
        {
            scanf("%d", &cost[i][j]);

            if(cost[i][j] == 0)
                cost[i][j] = INF;
        }
    }

    visited[0] = 1;

    printf("\nEdges in Minimum Spanning Tree:\n");

    while(edges < V - 1)
    {
        min = INF;
        u = -1;
        v = -1;

        for(i = 0; i < V; i++)
        {
            if(visited[i])
            {
                for(j = 0; j < V; j++)
                {
                    if(!visited[j] && cost[i][j] < min)
                    {
                        min = cost[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }

        if(u == -1)
        {
            printf("MST does not exist\n");
            return 0;
        }

        printf("%d - %d : %d\n", u, v, min);

        totalCost += min;
        visited[v] = 1;
        edges++;
    }

    printf("Minimum Cost = %d\n", totalCost);

    return 0;
}

/*
Time Complexity: Best O(V^2), Average O(V^2), Worst O(V^2) [O(E log V) with min-heap]
Space Complexity: O(V^2) | Auxiliary Space: O(V) [visited array]
Note: Vertex-based MST growing one component; better than Kruskal's for dense graphs.
*/
