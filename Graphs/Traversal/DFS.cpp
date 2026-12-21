#include <bits/stdc++.h>
using namespace std;

void DFSHelper(int node, const vector<int> adj[], vector<int> &vis, vector<int> &dfs)
{
    vis[node] = 1;
    dfs.push_back(node);

    for (int i : adj[node])
    {
        if (!vis[i])
        {
            DFSHelper(i, adj, vis, dfs);
        }        
    }

}

vector<int> DFSTraversal(int noOfNodes, vector<int> adj[])
{
    vector<int> vis(noOfNodes, 0);
    vector<int> dfs;

    DFSHelper(0, adj, vis, dfs);
    return dfs;
}

int main()
{

    return 0;
}