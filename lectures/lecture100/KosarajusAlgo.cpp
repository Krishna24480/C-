// Strongly Connected Compunents in Directed Graphs using Kosaraju's Alogrithm

#include <iostream>
#include <vector>
#include <unordered_map>
#include <list>
#include <stack>
using namespace std;

void dfs(int node, unordered_map<int, bool> &vis,
         stack<int> &st, unordered_map<int, list<int>> &adj)
{
    vis[node] = true;

    for (auto nbr : adj[node])
    {
        if (!vis[nbr])
        {
            dfs(nbr, vis, st, adj);
        }
    }
    // topo logic
    st.push(node);
}

void revDfs(int node, unordered_map<int, bool> &vis,
          unordered_map<int, list<int>> &adj)
{
    vis[node] = true;

    for (auto nbr : adj[node])
    {
        if (!vis[nbr])
        {
            revDfs(nbr, vis, adj);
        }
    }
}

int stronglyConnectedCompunent(int v, vector<vector<int>> &edges)
{
    // Create Adjacency List
    unordered_map<int, list<int>> adj;

    for (int i = 0; i < edges.size(); i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];

        // Directed edge: u -> v
        adj[u].push_back(v);
    }

    // topological sort
    stack<int> st;
    unordered_map<int, bool> vis;

    for (int i = 0; i < v; i++)
    {
        if (!vis[i])
        {
            dfs(i, vis, st, adj);
        }
    }
    // Create Tanspose Graph
    unordered_map<int, list<int>> transpose;

    for (int i = 0; i < v; i++)
    {
        vis[i] = 0;
        for (auto nbr : adj[i])
        {
            transpose[nbr].push_back(i);
        }
    }

    int count = 0;
    // dfs call for transpose
    while (!st.empty())
    {
        int top = st.top();
        st.pop();

        if (!vis[top])
        {
            count++;
            revDfs(top, vis, transpose);
        }
    }

    return count;
}

int main()
{
    // Sample Input:1
    // 5
    // 6
    // 0 1
    // 1 4
    // 4 0
    // 1 2
    // 2 3
    // 3 2

    // Sample Input:2
    // 5
    // 5
    // 0 2
    // 2 1
    // 1 0
    // 2 3
    // 3 4

    return 0;
}
