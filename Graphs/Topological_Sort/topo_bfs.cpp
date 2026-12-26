#include <bits/stdc++.h>
using namespace std;

vector<int> topoSortBFS(int v, vector<int> adj[])
{
    int indegree[v];
    for (int i = 0; i < v; i++)
    {
        indegree[i] = 0;
    }
    
    for (int i = 0; i < v; i++)
    {
        for (auto i : adj[i])
        {
            indegree[i]++;
        }
        
    }

    queue<int> q;
    
    for (int i = 0; i < v; i++)
    {
        if (indegree[i] == 0)
        {
            q.push(i);
        }
        
    }

    vector<int> topo;
    
    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        topo.push_back(node);

        for (auto i : adj[node])
        {
            indegree[i]--;
            if (indegree[i] == 0)
            {
                q.push(i);
            }
            
        }
    }
    
    return topo;
}

int main()
{

    return 0;
}