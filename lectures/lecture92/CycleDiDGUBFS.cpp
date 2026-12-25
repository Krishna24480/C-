// Cycle Detection in Directed Graph Using BFS

#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <list>
using namespace std;

int detectCycleinDirectedGraph(int n,vector<pair<int,int>>&edges)
{
    // Step 1: Create Adjacency List
    unordered_map<int, list<int>> adj;

    for (int i = 0; i < edges.size(); i++)
    {
        int u = edges[i].first - 1;
        int v = edges[i].second - 1;

        // Directed edge: u -> v
        adj[u].push_back(v);
    }

    // Find all Indgree
    vector<int> indgree(n);
    for (auto i : adj)
    {
        for (auto j : i.second)
        {
            indgree[j]++;
        }
    }

    // 0 Indgree walo ko push kar doo
    queue<int> q;
    for (int i = 0; i < n; i++)
    {
        if (indgree[i] == 0)
        {
            q.push(i);
        }
    }

    // DO BFS
    int count = 0;

    while (!q.empty())
    {
        int front = q.front();
        q.pop();

        // increase count
        count++;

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

    if (count == n)
    {
        return false;
    }
    return true;
}

int main()
{

    // Sample Input: Cycle Present in Directed Graph
    // 4
    // 4
    // 1 2
    // 2 3
    // 3 4
    // 4 2

    // Sample Input: Cycle not Present in Directed Graph
    // 4 3 1 2 2 3 3 4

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

    bool ans = detectCycleinDirectedGraph(n, edges);

    if (ans)
    {
        cout << "Cycle is Present in Directed Graph" << endl;
    }
    else
    {
        cout << "Cycle is Not Present in Directed Graph" << endl;
    }

    return 0;
}
