
// Shortest Path in Undirected Graph Using Dijkstra's Algorithm

#include <iostream>
#include <vector>
#include <set>
#include <unordered_map>
#include <limits.h>
#include <list>
using namespace std;

vector<int> dijkstra(vector<vector<int>> &vec, int vertices, int edges, int source)
{
    // Create Adjacency List
    unordered_map<int, list<pair<int, int>>> adj;

    for (int i = 0; i < edges; i++)
    {
        int u = vec[i][0];
        int v = vec[i][1];
        int w = vec[i][2];

        // Undirected Graph
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));
    }

    // Distance Array
    vector<int> dist(vertices, INT_MAX);

    // Set stores {distance, node}
    set<pair<int, int>> st;

    dist[source] = 0;
    st.insert(make_pair(0, source));

    while (!st.empty())
    {
        // Fetch Top Node
        auto top = *(st.begin());

        int nodeDistance = top.first;
        int topNode = top.second;

        // Remove Top Record
        st.erase(st.begin());

        // Traverse Neighbours
        for (auto neighbour : adj[topNode])
        {
            if (nodeDistance + neighbour.second < dist[neighbour.first])
            {
                // Find Previous Record
                auto record = st.find(
                    make_pair(dist[neighbour.first], neighbour.first));

                // If Record Found, Erase It
                if (record != st.end())
                {
                    st.erase(record);
                }

                // Update Distance
                dist[neighbour.first] = nodeDistance + neighbour.second;

                // Insert Updated Record
                st.insert(make_pair(dist[neighbour.first], neighbour.first));
            }
        }
    }

    return dist;
}

int main()
{
    // Sample Input:
    // 5 6
    // 0 1 7
    // 0 2 1
    // 0 3 2
    // 1 2 3
    // 1 4 1
    // 3 4 1
    // Source = 0

    int vertices, edges;

    // Input number of vertices and edges
    cout << "Input number of vertices : " << endl;
    cin >> vertices;
    cout << "Input number of edges : " << endl;
    cin >> edges;

    cout << "Input edges in the format: u v weight" << endl;

    vector<vector<int>> vec;

    // Input edges in the format: u v weight
    for (int i = 0; i < edges; i++)
    {
        int u, v, w;

        cin >> u >> v >> w;

        vec.push_back({u, v, w});
    }

    int source;

    cout << "Input source node : " << endl;
    // Input source node
    cin >> source;

    cout << endl;

    // Call Dijkstra Algorithm
    vector<int> ans = dijkstra(vec, vertices, edges, source);

    // Print Shortest Distances
    cout << "Shortest distances from source " << source << ":" << endl;

    for (int i = 0; i < vertices; i++)
    {
        if (ans[i] == INT_MAX)
        {
            cout << i << " -> INF" << endl;
        }
        else
        {
            cout << i << " -> " << ans[i] << endl;
        }
    }

    cout<<"array of shortest distances : ";
    for(int i=0;i<ans.size();i++)
    {
        cout<<ans[i]<<" ";
    }
    cout<<endl;

    return 0;
}
