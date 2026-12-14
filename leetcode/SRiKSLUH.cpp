#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <climits>
#include <algorithm>
using namespace std;

int kSorted(vector<vector<int>> &a, int k, int n)
{

    priority_queue<
        tuple<int, int, int>,
        vector<tuple<int, int, int>>,
        greater<tuple<int, int, int>>>
        pq;

    int maxi = INT_MIN;

    // Insert first element of every list
    for (int i = 0; i < k; i++)
    {
        pq.push(make_tuple(a[i][0], i, 0));
        maxi = max(maxi, a[i][0]);
    }

    int ans = INT_MAX;

    while (!pq.empty())
    {

        // Extract minimum element
        int mini = get<0>(pq.top());
        int row = get<1>(pq.top());
        int col = get<2>(pq.top());

        pq.pop();

        // Update minimum range
        ans = min(ans, maxi - mini);

        // Check if current list is exhausted
        if (col + 1 >= n)
        {
            break;
        }

        // Insert next element
        int nextVal = a[row][col + 1];

        pq.push(make_tuple(nextVal, row, col + 1));

        maxi = max(maxi, nextVal);
    }

    return ans;
}

int main()
{

    int k, n;
    cin >> k >> n;

    vector<vector<int>> a(k, vector<int>(n));

    // 3 5
    // 1 4 7 10 15
    // 2 5 8 11 16
    // 3 6 9 12 17

    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> a[i][j];
        }
    }

    cout << kSorted(a, k, n) << endl;

    return 0;
}