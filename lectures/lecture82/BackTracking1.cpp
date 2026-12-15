// BackTracking Day 1
// Rat in a Maze Trap

#include <iostream>
#include <vector>
using namespace std;

bool isSafe(int newX, int newY, vector<vector<bool>> &visited,
            vector<vector<int>> &arr, int n)
{
    if ((newX >= 0 && newX < n) && (newY >= 0 && newY < n) &&
        visited[newX][newY] != 1 && arr[newX][newY] == 1)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void solve(int x, int y, vector<vector<int>> &arr, int n, vector<string> &ans,
           vector<vector<bool>> &visited, string path)
{
    // Base Case
    if (x == n - 1 && y == n - 1)
    {
        ans.push_back(path);
        return;
    }

    // 4 Movements - D,L,R,U;

    // Down

    visited[x][y] = 1;

    if (isSafe(x + 1, y, visited, arr, n))
    {
        solve(x + 1, y, arr, n, ans, visited, path + 'D');
    }

    // Left
    if (isSafe(x, y-1, visited, arr, n))
    {
        solve(x , y-1, arr, n, ans, visited, path + 'L');
    }

    // Right
    if (isSafe(x, y + 1, visited, arr, n))
    {
        solve(x, y + 1, arr, n, ans, visited, path + 'R');
    }

    // UP
    if (isSafe(x - 1, y, visited, arr, n))
    {
        solve(x - 1, y, arr, n, ans, visited, path + 'U');
    }

    visited[x][y] = 0;
}

vector<string> searchMaze(vector<vector<int>> &arr, int n)
{
    vector<string> ans;
    vector<vector<bool>> visited(n, vector<bool>(n, 0));
    string path = "";
    if (arr[0][0] == 0)
    {
        return ans;
    }
    

    solve(0, 0, arr, n, ans, visited, path);
    return ans;
}

void Print(vector<string> Ans, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << Ans[i] <<" "<< endl;
    }
}

int main()
{
    // 1-OPEN;
    // 0-CLOSE;
    vector<vector<int>> arr = {{1, 0, 0, 0},
                               {1, 1, 0, 0},
                               {1, 1, 0, 0},
                               {0, 1, 1, 1}};

    int n = arr.size();

    vector<string> Ans = searchMaze(arr, n);

    cout << "All Posbile Ans of This Rat Maze Is: " << endl;
    Print(Ans, n);

    return 0;
}
