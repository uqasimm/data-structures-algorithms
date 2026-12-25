#include <bits/stdc++.h>
using namespace std;

int spanningTree(int v, vector<vector<int>> adj[])
{
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    vector<int> vis(v, 0);
    // weight, node
    pq.push({0, 0});
    int sum = 0;

    while (!pq.empty())
    {
        auto i = pq.top();
        pq.pop();
        int node = i.second;
        int weight = i.first;

        if (vis[node] == 1)
        {
            continue;
        }

        vis[node] = 1;
        sum += weight;
        for (auto i : adj[node])
        {
            int adjNode = i[0];
            int edgeWeight = i[1];
            if (!vis[adjNode])
            {
                pq.push({edgeWeight, adjNode});
            }
        }
    }

    return sum;    
}

int main()
{

    return 0;
}