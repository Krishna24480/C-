// TopoLogical Sort in Directed Unclycle Graph

#include <iostream>
#include <vector>
#include <unordered_map>
#include <stack>
#include <list>
using namespace std;

void toposort(int node, vector<bool> &visited,
              stack<int> &s, unordered_map<int, list<int>> &adj)
{
    visited[node] = 1;
    for (auto neighbour : adj[node])
    {
        // If neighbour is not visited
        if (!visited[neighbour])
        {
            toposort(neighbour, visited, s, adj);
        }
    }

    //IMP
    s.push(node);
}

vector<int> topologicalSort(vector<vector<int>> &edges, int u, int v)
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

    // call dfs topological sort util function for all components
    vector<bool> visited(v, false);
    stack<int> s;
    for (int i = 0; i < v; i++)
    {
        if (!visited[i])
        {
            toposort(i, visited, s, adj);
        }
    }

    vector<int> ans;

    while (!s.empty())
    {
        ans.push_back(s.top());
        s.pop();
    }
    return ans;
}


int main()
{
    // 6
    //6
    // 0 1
    // 0 2
    // 1 3
    // 2 3
    // 3 4
    // 3 5
     int u, v;

    cout << "Enter number of vertices: ";
    cin >> u;

    cout << "Enter number of edges: ";
    cin >> v;

    vector<vector<int>> edges;

    cout << "Enter edges (u v):" << endl;

    for (int i = 0; i < v; i++)
    {
        int a, b;
        cin >> a >> b;

        edges.push_back({a, b});
    }

    vector<int> ans = topologicalSort(edges, u, v);

    cout << "Topological Sort: ";

    for (auto i : ans)
    {
        cout << i << " ";
    }

    cout << endl;

    return 0;
}
