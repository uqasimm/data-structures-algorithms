#include <bits/stdc++.h>
using namespace std;

void topoSort(int node, vector<pair<int, int>> adj[], int vis[], stack<int> &st)
{
    vis[node] = 1;
    for (auto i : adj[node])
    {
        int v = i.first;
        if (!vis[v])
        {
            topoSort(v, adj, vis, st);
        }    
    }
    
    st.push(node);
}

vector<int> shortestPath(int n, int m, vector<int> edges[])
{
    vector<pair<int, int>> adj[n];
    for (int i = 0; i < m; i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];
        int wt = edges[i][2];
        adj[u].push_back({v, wt});
    }

    int vis[n];
    for (int i = 0; i < n; i++)
    {
        vis[i] = 0;
    }

    stack<int> st;

    for (int i = 0; i < n; i++)
    {
        if (!vis[i])
        {
            topoSort(i, adj, vis, st);
        }
    }

    vector<int> distance(n);
    for (int i = 0; i < n; i++)
    {
        distance[i] = 1e9;
    }
    distance[0] = 0;
    while (!st.empty())
    {
        int node = st.top();
        st.pop();

        for (auto i : adj[node])
        {
            int v = i.first;   
            int wt = i.second;

            if (distance[node] + wt < distance[v])
            {
                distance[v] = distance[node] + wt;
            }
        }
    }
    
    return distance;
}

int main()
{

    return 0;
}