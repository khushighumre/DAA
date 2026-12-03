
#include <stdio.h>
#include <stdlib.h>

int board[20][20], count = 0;

int isSafe(int row, int col, int n)
{
    int i, j;

    for(i = 0; i < row; i++)
        if(board[i][col] == 1)
            return 0;

    for(i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--)
        if(board[i][j] == 1)
            return 0;

    for(i = row - 1, j = col + 1; i >= 0 && j < n; i--, j++)
        if(board[i][j] == 1)
            return 0;

    return 1;
}

void solve(int row, int n)
{
    int col, i, j;

    if(row == n)
    {
        count++;

        printf("\nSolution %d:\n", count);

        for(i = 0; i < n; i++)
        {
            for(j = 0; j < n; j++)
                printf("%d ", board[i][j]);

            printf("\n");
        }

        return;
    }

    for(col = 0; col < n; col++)
    {
        if(isSafe(row, col, n))
        {
            board[row][col] = 1;

            solve(row + 1, n);

            board[row][col] = 0;
        }
    }
}

int main()
{
    int n;

    printf("Enter number of queens: ");
    scanf("%d", &n);

    solve(0, n);

    if(count == 0)
        printf("No solution exists\n");
    else
        printf("\nTotal solutions = %d\n", count);

    return 0;
}

/*
Time Complexity: Best O(n!), Average O(n!), Worst O(n!)
Space Complexity: O(n^2) | Auxiliary Space: O(n^2) [board + O(n) call stack]
Note: Backtracking prunes unsafe queen placements early instead of testing all n^n states.
*/
