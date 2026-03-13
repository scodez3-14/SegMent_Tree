#include<bits/stdc++.h>
using namespace std;

int32_t main(){
    // from x find farthest node y and then from y find farthest node z and the distance between y and z is the diameter of the tree
    int n;
    cin >> n;
    vector<vector<int>>g(n+1);
    for(int i=0; i<n-1; i++){
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int>dist(n+1, 0);
    vector<bool>vis(n+1, false);
    function<void(int)> bfs = [&](int src){
        queue<int>q;
        q.push(src);
        vis[src] = true;
        while(!q.empty()){
            int node = q.front();
            q.pop();       
            for(auto v : g[node]){
                if(!vis[v]){
                    vis[v] = true;
                    dist[v] = dist[node] + 1;
                    q.push(v);
                }
            }   
        }
    };
    bfs(1);
    int x = 1;
    int y=1;
    for(int i=1; i<=n; i++){
        if(dist[i] > dist[x]){
            y = i;
        }
    }

    int z=1;
    fill(vis.begin(), vis.end(), false);
    fill(dist.begin(), dist.end(), 0);
    bfs(y);
    for(int i=1; i<=n; i++){
        if(dist[i] > dist[z]){
            z = i;
        }
    }
    cout << dist[z] << endl;
    return 0;
}