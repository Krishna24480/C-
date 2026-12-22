// Cycle Detectin in UnDirected Graph Using BFS

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <list>
using namespace std;

bool isCycleBFS(int src, unordered_map<int, bool> &visited, unordered_map<int, list<int>> &adj)
{
    unordered_map<int, int> parent;
    parent[src] = -1;

    visited[src] = 1;

    queue<int> q;
    q.push(src);

    while (!q.empty())
    {
        int front = q.front();
        q.pop();

        for (auto neighbour : adj[front])
        {
            if (visited[neighbour] == true && neighbour != parent[front])
            {
                return true;
            }
            else if (!visited[neighbour])
            {
                q.push(neighbour);
                visited[neighbour] = 1;
                parent[neighbour] = front;
            }
        }
    }
    return false;
}

string cycleDetection(vector<vector<int>> &edges, int n, int m)
{
    // Create Adjacency List
    unordered_map<int, list<int>> adj;

    for (int i = 0; i < m; i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Handle disconnected components
    unordered_map<int, bool> visited;

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            bool ans = isCycleBFS(i, visited, adj);

            if (ans)
            {
                return "Yes";
            }
        }
    }

    return "No";
}

int main()
{
    // Input:
    // 5 5
    //  0 1
    //  1 2
    //  2 3
    //  3 4
    //  4 0 //Ans:Yes

    // 5 4 0 1 0 2 1 3 1 4 //Ans:NO

    int n,
        m;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> m;

    vector<vector<int>> edges(m, vector<int>(2));

    cout << "Enter edges (u v): " << endl;

    for (int i = 0; i < m; i++)
    {
        cin >> edges[i][0] >> edges[i][1];
    }

    string ans = cycleDetection(edges, n, m);

    cout << "Cycle Present: " << ans << endl;

    return 0;
}