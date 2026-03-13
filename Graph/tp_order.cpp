#include<bits/stdc++.h>
using namespace std;

// only for directed acyclic graph
vector<int>topo;
int indegree[100001];
void dfs(int node, vector<int> adj[], vector<bool> &vis, vector<int> &topo){
    vis[node] = true;
    for(auto it : adj[node]){
        if(!vis[it]){
            dfs(it, adj, vis, topo);
        }
    }
    topo.push_back(node);
}

// khans algorithm is used for topological sort using bfs
// use priority queue to get the lexicographically smallest topo sort
// longest path in a dag is the maximum distance from a source node to any other node in the graph
// to find the longest path in a dag we can use topological sort and then relax the edges in the order of topo sort

void bfs(int n, vector<int> adj[]){
    // using bfs we can also find the topo sort 
    // using indegree array and queue 
    queue<int> q;
    for(int i=1; i<=n; i++){
        if(indegree[i] == 0){
            q.push(i);
        }
    }

    while(!q.empty()){
        int node = q.front();
        q.pop();
        topo.push_back(node);
        for(auto it : adj[node]){
            indegree[it]--;
            if(indegree[it] == 0){
                q.push(it);
            }
        }
    }


}
void solve(){
   // first we have to reverse the edges 
   // using dfs , topo array 
   int n, m;
   cin >> n >> m;
   vector<int> adj[n+1];
   for(int i=0; i<m; i++){
       int u, v;
         cin >> u >> v;
            adj[v].push_back(u); // reverse the edges
            indegree[u]++;
           

    }
    vector<bool> vis(n+1, false);
    vector<int> topo;
    for(int i=1; i<=n; i++){
        if(!vis[i]){
            dfs(i, adj, vis, topo);
        }
    }
  // reverse the topo array and print it
   reverse(topo.begin(), topo.end());
    for(auto it : topo){    
        cout << it << " ";
    }   

    vector<int> dist(n+1, INT_MIN);
    dist[topo[0]] = 0; // distance of source node is 0
    for(int i : topo){
        if(dist[i==INT_MIN]){
            continue;
        }
        for(auto it : adj[i]){
            dist[it] = max(dist[it], dist[i]+1);// let say we are comig from u->v then maxx of v is dp[v]+max of all neighbours of v(all u such that u->v)
        }
    }



}


int32_t main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        solve();
    }
    return 0;
}