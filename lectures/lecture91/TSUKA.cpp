// Topological Sort Using Kahn'S Algorithm in Graphs

#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <list>
using namespace std;

vector<int> topologicalSort(vector<vector<int>> &edges, int v, int e)
{
    // Step 1: Create Adjacency List
    unordered_map<int, list<int>> adj;

    for (int i = 0; i < edges.size(); i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];

        // Directed edge: u -> v
        adj[u].push_back(v);
    }

    // Find all Indgree
    vector<int> indgree(v);
    for (auto i : adj)
    {
        for (auto j : i.second)
        {
            indgree[j]++;
        }
    }

    // 0 Indgree walo ko push kar doo
    queue<int> q;
    for (int i = 0; i < v; i++)
    {
        if (indgree[i] == 0)
        {
            q.push(i);
        }
    }

    // DO BFS
    vector<int> ans;

    while (!q.empty())
    {
        int front = q.front();
        q.pop();

        // Ans Store
        ans.push_back(front);

        // neighour indgree Update
        for (auto neighbour : adj[front])
        {
            indgree[neighbour]--;
            if (indgree[neighbour] == 0)
            {
                q.push(neighbour);
            }
        }
    }
    return ans;
}

int main()
{
    // 6
    // 6
    // 0 1
    // 1 2
    // 1 3
    // 2 5
    // 3 5
    // 5 4

    int v, e;

    cout << "Enter number of vertices: ";
    cin >> v;

    cout << "Enter number of edges: ";
    cin >> e;

    vector<vector<int>> edges;

    cout << "Enter edges (u v):" << endl;

    for (int i = 0; i < v; i++)
    {
        int a, b;
        cin >> a >> b;

        edges.push_back({a, b});
    }

    vector<int> ans = topologicalSort(edges, v, e);

    cout << "Topological Sort: ";

    for (auto i : ans)
    {
        cout << i << " ";
    }

    cout << endl;

    return 0;
}
