#include <bits/stdc++.h>
using namespace std;
int main(){
    int n, m;
    cin >> n >> m;
    // int adj[n+1][n+1];

    // for (int i = 0; i < m; i++)
    // {
    //     int u, v;
    //     cin >> u >> v;
    //     adj[u][v] = 1;
    //     adj[v][u] = 1;
    // }

    vector<int> adj[n+1];

    // vector<pair<int, int>> adj[n+1] for weighted graphs; where first comes the vertex and then the weight

    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);

        // if the graph is directed then this line isnt necessary and space complexity reduces from O(2E) to just O(E)
        // adj[v].push_back(u); 
    }

    return 0;
}