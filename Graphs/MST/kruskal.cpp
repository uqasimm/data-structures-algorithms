#include <bits/stdc++.h>
using namespace std;

class disjointSet
{
    vector<int> rank, parent, size;

public:
    disjointSet(int n)
    {
        rank.resize(n + 1, 0);
        size.resize(n + 1);
        parent.resize(n + 1);
        for (int i = 0; i <= n; i++)
        {
            parent[i] = i;
            size[i] = 1;
        }
    }

    int findUltParent(int node)
    {
        if (node == parent[node])
        {
            return;
        }

        return parent[node] = findUltParent(parent[node]);
    }

    void unionByRank(int u, int v)
    {
        int ulp_u = findUltParent(u);
        int ulp_v = findUltParent(v);

        if (ulp_u == ulp_v)
        {
            return;
        }

        if (rank[ulp_u] < rank[ulp_v])
        {
            parent[ulp_u] = ulp_v;
        }
        else if (rank[ulp_u] > rank[ulp_v])
        {
            parent[ulp_v] = ulp_u;
        }
        else
        {
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
    }

    void unionBySize(int u, int v)
    {
        int ulp_u = findUltParent(u);
        int ulp_v = findUltParent(v);

        if (ulp_u == ulp_v)
        {
            return;
        }

        if (size[ulp_u] < size[ulp_v])
        {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }

        else
        {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};

int kruskalMST(int v, vector<vector<int>> adj[])
{
    vector<pair<int, pair<int, int>>> edges;
    for (int i = 0; i < v; i++)
    {
        for (auto it : adj[i])
        {
            int adjNode = it[0];
            int weight = it[1];
            int node = i;

            edges.push_back({weight, {node, adjNode}});
        }
    }

    disjointSet ds(v);

    sort(edges.begin(), edges.end());
    int mstWeight = 0;
    for (auto i : edges)
    {
        int wt = i.first;
        int u = i.second.first;
        int v = i.second.second;

        if (ds.findUltParent(u) != ds.findUltParent(v))
        {
            mstWeight += wt;
            ds.unionBySize(u, v);
        }
    }

    return mstWeight;
}

int main()
{

    return 0;
}