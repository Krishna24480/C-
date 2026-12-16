// BackTracking Day 2
// N-Queen Problem

#include <iostream>
#include <vector>
using namespace std;

void addSolution(vector<vector<int>> &ans, vector<vector<int>> &board,int n)
{
    vector<int> temp;

    for (int i = 0; i < n; i++)
    {
     for (int j = 0; j < n; j++)
     {
         temp.push_back(board[i][j]);
     }
    }
    ans.push_back(temp);
}

bool isSafe(int row,int col, vector<vector<int>> &board, int n)
{
    int x = row;
    int y = col;

    //Check for Same Row
   while (y>=0)
   {
       if (board[x][y] == 1)
       {
           return false;
       }
       y--;
   }

   x = row;
   y = col;

   //Check for UP Diagonal
   while (x>=0 && y>=0)
   {
       if (board[x][y] == 1)
       {
           return false;
       }
       y--;
       x--;
   }

   // Check for Down Diagonal
   while (x < n && y >= 0)
   {
       if (board[x][y] == 1)
       {
           return false;
       }
       y--;
       x++;
   }

   return true;
}

void solve(int col, vector<vector<int>> &ans, vector<vector<int>> &board, int n)
{
    //Base Case
    if (col == n)
    {
        addSolution(ans, board,n);
        return;
    }

    //Solve 1 Case and Rest Recursion will Take Care
    for (int row = 0; row < n; row++)
    {
        if (isSafe(row, col,board,n))
        {
            //If Placing Queen is Safe
            board[row][col] = 1;
            solve(col + 1, ans, board, n);
            //BackTrack
            board[row][col] = 0;
        }       
    }
}

vector<vector<int>> nQueens(int n)
{
    vector<vector<int>> board(n, vector<int>(n, 0));
    vector<vector<int>> ans;

    solve(0, ans, board, n);
    return ans;
}

void Print(vector<vector<int>> ans,int n){

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << ans[i][j] <<" ";
        }
        cout << endl;
    }
}

int main()
{
    int n;
    cout << "Enter The Chess Board Size: " << endl;
    cin >> n;

    vector<vector<int>> ans = nQueens(n);
    Print(ans, n);

    return 0;
}
