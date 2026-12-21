#include <bits/stdc++.h>
using namespace std;

vector<int> BFSTraversal(int noOfNodes, vector<int> adj[])
{
    int vis[noOfNodes] = {0};
    vis[0] = 1;
    queue<int> q;
    q.push(0);
    vector<int> bfs;

    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        bfs.push_back(node);

        for (auto i : adj[node])
        {
            if (!vis[i])
            {
                vis[i] = 1;
                q.push(i);
            }
            
        }
        
    }
    return bfs;
}

int main()
{

    return 0;
}