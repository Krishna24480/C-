// BFS: Breadth-First Search In Graph

#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
#include <queue>
using namespace std;

class Graph
{

public:
    unordered_map<int, set<int>> adjList;

    // Add Edge
    void addEdge(int u, int v, bool direction)
    {

        // direction = 0 -> Undirected
        // direction = 1 -> Directed

        adjList[u].insert(v);

        if (direction == 0)
        {
            adjList[v].insert(u);
        }
    }

    // Print Adjacency List
    void printAdjList()
    {

        cout << "\nAdjacency List:" << endl;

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

    // BFS Traversal of One Component
    void bfs(int start,
             unordered_map<int, bool> &visited,
             vector<int> &ans)
    {

        queue<int> q;

        q.push(start);
        visited[start] = true;

        while (!q.empty())
        {

            int frontNode = q.front();
            q.pop();

            ans.push_back(frontNode);

            for (auto neighbour : adjList[frontNode])
            {

                if (!visited[neighbour])
                {

                    q.push(neighbour);
                    visited[neighbour] = true;
                }
            }
        }
    }

    // BFS for Disconnected Graph
    vector<int> BFS(int vertex)
    {

        unordered_map<int, bool> visited;
        vector<int> ans;

        for (int i = 0; i < vertex; i++)
        {

            if (!visited[i])
            {
                bfs(i, visited, ans);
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

    cout << "Enter number of vertices and edges: ";
    cin >> vertex >> edge;

    Graph g;

    cout << "Enter edges (u v):" << endl;

    for (int i = 0; i < edge; i++)
    {

        int u, v;
        cin >> u >> v;

        g.addEdge(u, v, 0);
    }

    // Print Adjacency List
    g.printAdjList();

    // BFS Traversal
    vector<int> result = g.BFS(vertex);

    cout << "\nBFS Traversal: ";

    for (auto node : result)
    {
        cout << node << " ";
    }

    cout << endl;

    return 0;
}
