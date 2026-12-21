#include <bits/stdc++.h>
using namespace std;

bool isBipartite(int noOfNodes, vector<int> adj[])
{
    queue<int> q;
    q.push(0);
    int color[noOfNodes];
    for (int i = 0; i < noOfNodes; i++)
    {
        color[i] = -1;
    }

    color[0] = 0;

    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        for (auto i : adj[node])
        {
            if (color[i] == -1)
            {
                color[i] = !color[node];
                q.push(i);
            }
            else if (color[i] == color[node])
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