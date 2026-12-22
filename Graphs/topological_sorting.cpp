#include <bits/stdc++.h>
using namespace std;

void dfs(int node, int visited[], stack<int> &st, vector<int> adj[])
{
    visited[node] = 1;
    for (auto i : adj[node])
    {
        if (!visited[i])
        {
            dfs(i, visited, st, adj);
        }
    }
    st.push(node);
}

vector<int> topoSort(int V, vector<int> adj[])
{
    int visisted[V];
    for (int i = 0; i < V; i++)
    {
        visisted[i] = 0;
    }

    stack<int> st;
    for (int i = 0; i < V; i++)
    {
        if (!visisted[i])
        {
            dfs(i, visisted, st, adj);
        }
    }

    vector<int> ans;
    while (!st.empty())
    {
        ans.push_back(st.top());
        st.pop();
    }

    return ans;
}

int main()
{

    return 0;
}