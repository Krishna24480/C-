// Minimum Spanning Tree Using Prim's Algorithm in Undirected Graph

#include <iostream>
#include <vector>
#include <unordered_map>
#include <limits.h>
#include <list>
using namespace std;

vector<pair<pair<int, int>, int>> calculatePrimsMST(int n, int m, vector<pair<pair<int, int>, int>> &g)
{
    // Create Adjacency List
    unordered_map<int, list<pair<int, int>>> adj;

    for (int i = 0; i < g.size(); i++)
    {
        int u = g[i].first.first;
        int v = g[i].first.second;
        int w = g[i].second;

        // Undirected Graph
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));
    }

    vector<int> key(n + 1);
    vector<bool> mst(n + 1);
    vector<int> parent(n + 1);

    for (int i = 0; i <= n; i++)
    {
        key[i] = INT_MAX;
        parent[i] = -1;
        mst[i] = false;
    }

    // Let's Start the Algo
    key[1] = 0;
    parent[1] = -1;

    for (int i = 0; i < n; i++)
    {
        int mini = INT_MAX;
        int u;

        // Find the mini wali node
        for (int v = 1; v <= n; v++)
        {
            if (mst[v] == false && key[v] < mini)
            {
                u = v;
                mini = key[v];
            }
        }

        // Mark min node as true
        mst[u] = true;

        // check its adj nodes
        for (auto it : adj[u])
        {
            int v = it.first;
            int w = it.second;

            if (mst[v] == false && w < key[v])
            {
                parent[v] = u;
                key[v] = w;
            }
        }
    }

    vector<pair<pair<int, int>, int>> result;

    for (int i = 2; i <= n; i++)
    {
        result.push_back({{parent[i], i}, key[i]});
    }

    return result;
}

int main()
{

    // Sample Input: 1
    // 1
    // 5 15
    // 1 2 21
    // 1 4 16
    // 2 1 12
    // 2 3 13
    // 2 4 18
    // 2 5 15
    // 3 2 13
    // 3 5 17
    // 4 1 16
    // 4 2 18
    // 4 5 19
    // 5 1 18
    // 5 2 15
    // 5 3 17
    // 5 4 19

    // Sample Input: 2
    // 1
    // 4 5
    // 1 2 10
    // 1 3 6
    // 2 3 5
    // 2 4 15
    // 3 4 4

    cout << "Enter text cases: ";
    int t;
    cin >> t;

    while (t--)
    {

        int n;
        int m;
        cout << "Enter number of nodes ";
        cin >> n;

        cout << "Enter number of edges ";
        cin >> m;

        vector<pair<pair<int, int>, int>> g;

        for (int i = 0; i < m; i++)
        {
            int u, v, w;
            cout << "Enter edge (u, v) and weight w: ";
            cin >> u >> v >> w;

            g.push_back({{u, v}, w});
        }

        vector<pair<pair<int, int>, int>> ans;

        ans = calculatePrimsMST(n, m, g);

        cout << "Minimum Spanning Tree Edges:" << endl;

        int totalWeight = 0;

        for (int i = 0; i < ans.size(); i++)
        {
            int u = ans[i].first.first;
            int v = ans[i].first.second;
            int w = ans[i].second;

            cout << u << " - " << v << " : " << w << endl;

            totalWeight += w;
        }

        cout << "Total MST Weight: " << totalWeight << endl;
    }
    return 0;
}