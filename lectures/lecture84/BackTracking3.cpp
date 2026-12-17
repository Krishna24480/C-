// BackTracking Day 3
// Sudoku Solver Problem

#include <iostream>
#include <vector>
using namespace std;

bool isSafe(int row, int col, vector<vector<int>> &board, int val)
{

    int n = board[0].size();

    for (int i = 0; i < n; i++)
    {
        // Check Row
        if (board[row][i] == val)
        {
            return false;
        }

        // Check Coloum
        if (board[i][col] == val)
        {
            return false;
        }

        // Check 3*3 Matrix
        if (board[3 * (row / 3) + i / 3][3 * (col / 3) + i % 3] == val)
        {
            return false;
        }
    }
    return true;
}

bool solve(vector<vector<int>> &board)
{
    int n = board[0].size();

    for (int row = 0; row < n; row++)
    {
        for (int col = 0; col < n; col++)
        {
            // cell empty
            if (board[row][col] == 0)
            {
                for (int val = 1; val <= 9; val++)
                {
                    if (isSafe(row, col, board, val))
                    {
                        board[row][col] = val;
                        // Recursive Call
                        bool NextPossibleSolution = solve(board);
                        if (NextPossibleSolution)
                        {
                            return true;
                        }
                        else
                        {
                            board[row][col] = 0;
                        }
                    }
                }
                return false;
            }
        }
    }
    return true;
}

void solveSudoku(vector<vector<int>> &sudoku)
{
    solve(sudoku);
}

void print(vector<vector<int>> &sudoku, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << sudoku[i][j] << " ";
        }
        cout << endl;
    }
}

int main()
{
    // vector<vector<int>> sudoku = {
    //     {3, 0, 6, 5, 0, 8, 4, 0, 0},
    //     {5, 2, 0, 0, 0, 0, 0, 0, 0},
    //     {0, 8, 7, 0, 0, 0, 0, 3, 1},
    //     {0, 0, 3, 0, 1, 0, 0, 8, 0},
    //     {9, 0, 0, 8, 6, 3, 0, 0, 5},
    //     {0, 5, 0, 0, 9, 0, 6, 0, 0},
    //     {1, 3, 0, 0, 0, 0, 2, 5, 0},
    //     {0, 0, 0, 0, 0, 0, 0, 7, 4},
    //     {0, 0, 5, 2, 0, 6, 3, 0, 0},
    // };

    vector<vector<int>> sudoku = {
        {5, 3, 0, 6, 7, 8, 9, 1, 2},
        {6, 7, 2, 1, 9, 5, 3, 4, 8},
        {1, 9, 8, 3, 4, 2, 5, 6, 7},
        {8, 5, 9, 7, 6, 1, 4, 2, 3},
        {4, 2, 6, 8, 5, 3, 7, 9, 1},
        {7, 1, 3, 9, 2, 4, 8, 5, 6},
        {9, 6, 1, 5, 3, 7, 2, 8, 4},
        {2, 8, 7, 4, 1, 9, 6, 3, 5},
        {3, 4, 5, 2, 8, 6, 1, 7, 9}};

    int n = sudoku.size();

    cout << "Printing Sudoku Before Solving it: " << endl;
    print(sudoku, n);
    cout << endl;

    cout << "Printing Sudoku After Solving it: " << endl;
    solveSudoku(sudoku);
    print(sudoku, n);

    return 0;
}
