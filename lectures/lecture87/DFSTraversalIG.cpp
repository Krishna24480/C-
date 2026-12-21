// DFS: Depth-First Search In Graph

#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
using namespace std;

class Graph
{

public:
    unordered_map<int, set<int>> adjList;

    // Add Edge
    void addEdge(int u, int v, bool direction)
    {

        adjList[u].insert(v);

        if (direction == 0)
        {
            adjList[v].insert(u);
        }
    }

    // Print Adjacency List
    void printAdjList()
    {

        cout << "\nAdjacency List:\n";

        for (auto node : adjList)
        {

            cout << node.first << " -> ";

            for (auto neighbour : node.second)
            {
                cout << neighbour << " ";
            }

            cout << endl;
        }
    }

    // DFS Traversal
    void dfs(int node,
             unordered_map<int, bool> &visited,
             vector<int> &ans)
    {

        visited[node] = true;

        ans.push_back(node);

        for (auto neighbour : adjList[node])
        {

            if (!visited[neighbour])
            {

                dfs(neighbour, visited, ans);
            }
        }
    }

    // DFS for disconnected graph
    vector<int> DFS(int vertex)
    {

        unordered_map<int, bool> visited;
        vector<int> ans;

        for (int i = 0; i < vertex; i++)
        {

            if (!visited[i])
            {

                dfs(i, visited, ans);
            }
        }

        return ans;
    }
};

int main()
{
    // Input:
    // 5 4
    // 0 1 0 2 1 3 3 4

    int vertex, edge;

    cout << "Enter vertices and edges: ";
    cin >> vertex >> edge;

    Graph g;

    cout << "Enter edges:\n";

    for (int i = 0; i < edge; i++)
    {

        int u, v;
        cin >> u >> v;

        g.addEdge(u, v, 0);
    }

    g.printAdjList();

    vector<int> result = g.DFS(vertex);

    cout << "\nDFS Traversal: ";

    for (auto node : result)
    {
        cout << node << " ";
    }

    cout << endl;

    return 0;
}