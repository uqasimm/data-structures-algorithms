#include <bits/stdc++.h>
using namespace std;

bool dfs(int node, int col, int color[], vector<int> adj[])
{
    color[node] = col;
    for (auto i : adj[node])
    {
        if (color[i] == -1)
        {
            if (dfs(i, !col, color, adj) == false)
            {
                return false;
            }
        }
        else if (color[i] == col)
        {
            return false;
        }
    }
    return true;
}

bool isBipartite(int noOfNodes, vector<int> adj[])
{
    int color[noOfNodes];
    for (int i = 0; i < noOfNodes; i++)
    {
        color[i] = -1;
    }

    for (int i = 0; i < noOfNodes; i++)
    {
        if (color[i] == -1)
        {
            if (dfs(i, 0, color, adj) == false)
            {
                return false;
            }
        }
    }
    return true;
}

int main()
{

    return 0;
}