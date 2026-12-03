
#include <stdio.h>

int board[9][9];

int isSafe(int row, int col, int num)
{
    int i, j;

    for(i = 0; i < 9; i++)
    {
        if(board[row][i] == num)
            return 0;

        if(board[i][col] == num)
            return 0;
    }

    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for(i = 0; i < 3; i++)
    {
        for(j = 0; j < 3; j++)
        {
            if(board[startRow + i][startCol + j] == num)
                return 0;
        }
    }

    return 1;
}

int solve()
{
    int row, col, num;

    for(row = 0; row < 9; row++)
    {
        for(col = 0; col < 9; col++)
        {
            if(board[row][col] == 0)
            {
                for(num = 1; num <= 9; num++)
                {
                    if(isSafe(row, col, num))
                    {
                        board[row][col] = num;

                        if(solve())
                            return 1;

                        board[row][col] = 0;
                    }
                }

                return 0;
            }
        }
    }

    return 1;
}

int main()
{
    int i, j;

    printf("Enter Sudoku grid (use 0 for empty cells):\n");

    for(i = 0; i < 9; i++)
        for(j = 0; j < 9; j++)
            scanf("%d", &board[i][j]);

    if(solve())
    {
        printf("\nSolved Sudoku:\n");

        for(i = 0; i < 9; i++)
        {
            for(j = 0; j < 9; j++)
                printf("%d ", board[i][j]);

            printf("\n");
        }
    }
    else
    {
        printf("No solution exists\n");
    }

    return 0;
}

/*
Time Complexity: Best O(1), Average O(9^k), Worst O(9^k) [k = empty cells, <= 81]
Space Complexity: O(1) | Auxiliary Space: O(1) [fixed 9x9 grid, depth <= 81]
Note: Backtracking checks row, column, and 3x3 subgrid constraints before recursing.
*/
     