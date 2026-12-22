#include <bits/stdc++.h>
using namespace std;

// src means "starting node"

vector<int> shortestPath(vector<vector<int>> &edges, int n, int m, int src)
{
    vector<int> adj[n];
    for (auto i : edges)
    {
        adj[i[0]].push_back(i[1]);
        adj[i[1]].push_back(i[0]);
    }
    
    int distance[n];
    for (int i = 0; i < n; i++)
    {
        distance[i] = 1e9;
    }

    distance[src] = 0;
    queue<int> q;
    q.push(src);

    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        for (auto i : adj[node])
        {
            if (distance[node] + 1 < distance[i])
            {
                distance[i] = distance[node] + 1;
                q.push(i);
            }
        }
    }
    vector<int> ans(n, -1);
    for (int i = 0; i < m; i++)
    {
        if (distance[i] != 1e9)
        {
            ans[i] = distance[i];
        }    
    }

    return ans;
}

int main()
{

    return 0;
}