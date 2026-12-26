// Shortest Path in UnDirected Graph

#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <list>
using namespace std;

void Reverse(vector<int> &ans, int n)
{

    int m = 0;
    int s = n - 1;

    while (s > m)
    {
        swap(ans[m], ans[s]);
        m++;
        s--;
    }
}

vector<int> shortestPath(vector<pair<int, int>> edges, int m, int n, int s, int t)
{
    //  Step 1: Create Adjacency List
    unordered_map<int, list<int>> adj;

    for (int i = 0; i < edges.size(); i++)
    {
        int u = edges[i].first;
        int v = edges[i].second;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Do BFS
    unordered_map<int, bool> visited;
    unordered_map<int, int> parent;

    queue<int> q;
    q.push(s);
    parent[s] = -1;
    visited[s] = true;

    while (!q.empty())
    {
        int front = q.front();
        q.pop();

        for (auto i : adj[front])
        {
            if (!visited[i])
            {
                visited[i] = true;
                parent[i] = front;
                q.push(i);
            }
        }
    }

    // Prepare Shortest Path
    vector<int> ans;
    int currNode = t;
    ans.push_back(t);

    while (currNode != s)
    {
        currNode = parent[currNode];
        ans.push_back(currNode);
    }

    Reverse(ans, ans.size());

    return ans;
}

int main()
{
    //Input:
    //8
    //9
    // 1 2
    // 1 3
    // 1 4
    // 2 5
    // 5 8
    // 3 8
    // 4 6
    // 6 7
    // 7 8

    int n, m;
    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> m;

    vector<pair<int, int>> edges;

    cout << "Enter edges (u v): " << endl;
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;

        edges.push_back({u, v});
    }

    cout << endl;

    int s;
    cout << "Staring Point of Path ";
    cin >> s;
    cout << endl;

    int t;
    cout << "Destination Point of Path ";
    cin >> t;
    cout << endl;

    vector<int> ans = shortestPath(edges, m, n, s, t);

    for (int i = 0; i < ans.size(); i++)
    {
        cout << ans[i] << "->";
    }

    return 0;
}
