// Cycle Detection in Directed Graph Using DFS

#include <iostream>
#include <vector>
#include <unordered_map>
#include <list>
using namespace std;

bool checkCycleDFS(int node,
                   unordered_map<int, bool> &visited,
                   unordered_map<int, bool> &dfsVisited,
                   unordered_map<int, list<int>> &adj)
{
    visited[node] = true;
    dfsVisited[node] = true;

    for (auto neighbour : adj[node])
    {
        // If neighbour is not visited
        if (!visited[neighbour])
        {
            bool cycleDetected = checkCycleDFS(
                neighbour, visited, dfsVisited, adj);

            if (cycleDetected)
            {
                return true;
            }
        }

        // If neighbour is already present in current DFS path
        else if (dfsVisited[neighbour])
        {
            return true;
        }
    }

    // Backtracking: Remove node from current DFS path
    dfsVisited[node] = false;

    return false;
}

bool detectCycleinDirectedGraph(
    int n, vector<pair<int, int>> &edges)
{
    // Step 1: Create Adjacency List
    unordered_map<int, list<int>> adj;

    for (int i = 0; i < edges.size(); i++)
    {
        int u = edges[i].first;
        int v = edges[i].second;

        // Directed edge: u -> v
        adj[u].push_back(v);
    }

    // Step 2: Create visited and dfsVisited maps
    unordered_map<int, bool> visited;
    unordered_map<int, bool> dfsVisited;

    // Step 3: Check all components using DFS
    for (int i = 1; i <= n; i++)
    {
        if (!visited[i])
        {
            bool cycleFound = checkCycleDFS(
                i, visited, dfsVisited, adj);

            if (cycleFound)
            {
                return true;
            }
        }
    }

    return false;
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
