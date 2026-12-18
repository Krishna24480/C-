#include <iostream>
#include <unordered_map>
#include <list>
using namespace std;

class Graph
{

public:
    unordered_map<int, list<int>> adj;

    void addEdge(int u, int v, bool direction)
    {
        // direction = 0 -> undirected Graph
        // direction = 1 -> directed Graph

        // Create an Edge from u to v
        adj[u].push_back(v);

        if (direction == 0)
        {
            adj[v].push_back(u);
        }
    }

    void printAdjList()
    {
        for (auto i : adj)
        {
            cout << i.first << "->";
            for (auto j : i.second)
            {
                cout << j << ", ";
            }
            cout << endl;
        }
    }
};

int main()
{
    int n;
    cout << "Enter The No. of Nodes: " << endl;
    cin >> n;

    int m;
    cout << "Enter The No. of Edges: " << endl;
    cin >> m;

    Graph g;
    for (int i = 0; i < m; i++)
    {
        int u, v;

        cin >> u >> v;

        //Creating an Undirected Graph
        g.addEdge(u, v, 0);
    }
    
    //Printing Graph
    g.printAdjList();

    return 0;
}