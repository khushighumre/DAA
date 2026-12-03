
#include <stdio.h>

struct Edge
{
    int src, dest, weight;
};

int find(int parent[], int i)
{
    while(parent[i] != i)
        i = parent[i];

    return i;
}

void unionSet(int parent[], int x, int y)
{
    int xroot = find(parent, x);
    int yroot = find(parent, y);

    parent[xroot] = yroot;
}

int main()
{
    int V, E, i, j, count = 0, totalCost = 0;

    struct Edge edge[100], temp;

    int parent[100];

    printf("Enter number of vertices and edges: ");
    scanf("%d %d", &V, &E);

    printf("Enter source destination and weight:\n");

    for(i = 0; i < E; i++)
        scanf("%d %d %d", &edge[i].src,
              &edge[i].dest, &edge[i].weight);

    // Sort edges by weight
    for(i = 0; i < E - 1; i++)
    {
        for(j = 0; j < E - i - 1; j++)
        {
            if(edge[j].weight > edge[j + 1].weight)
            {
                temp = edge[j];
                edge[j] = edge[j + 1];
                edge[j + 1] = temp;
            }
        }
    }

    // Initially, every vertex is its own parent
    for(i = 0; i < V; i++)
        parent[i] = i;

    printf("\nEdges in Minimum Spanning Tree:\n");

    for(i = 0; i < E && count < V - 1; i++)
    {
        int x = find(parent, edge[i].src);
        int y = find(parent, edge[i].dest);

        if(x != y)
        {
            printf("%d - %d : %d\n",
                   edge[i].src, edge[i].dest,
                   edge[i].weight);

            totalCost += edge[i].weight;
            unionSet(parent, x, y);
            count++;
        }
    }

    if(count != V - 1)
        printf("MST does not exist\n");
    else
        printf("Minimum Cost = %d\n", totalCost);

    return 0;
}

/*
Time Complexity: Best O(E^2), Average O(E^2), Worst O(E^2) [O(E log E) with fast sort + DSU]
Space Complexity: O(V + E) | Auxiliary Space: O(V) [parent array]
Note: Edge-based MST using Union-Find to avoid cycles; better than Prim's for sparse graphs.
*/
