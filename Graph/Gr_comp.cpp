/*
   
   Helloworld("Printf");

*/

#include <bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr);
#define int long long
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define printarr(x) for (auto &i : x) cout << i << " "; cout << "\n"
#define YesNo(x) cout << ((x) ? "Yes\n" : "No\n")
#define endl '\n'

using ll = long long;
using i128 = __int128;
using pii = pair<int,int>;
using vi = vector<int>;

const int MOD = 1e9 + 7;
const int INF = 1e18;

template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<typename T> istream& operator >> (istream& i, vector<T> &vec){for(auto &x: vec) i >> x; return i;}


mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

inline int randInt(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

vector<vector<int>>g;
vector<int>vis;

void dfs(int node,int comp){
    vis[node]=comp;
    for(auto v:g[node]){
        if(!vis[v]){
            dfs(v,comp);
        }
    }

} 

void solve(){

    int n,m;
    cin>>n>>m;
    g.clear();
    g.resize(n+1);
    vis.assign(n+1,0);
    for(int i=0;i<m;i++){
        int a,b;
        cin>>a>>b;
        g[a].pb(b);
        g[b].pb(a);
    }
    int comp_cnt=0;
    for(int i=1;i<=n;i++){
        if(!vis[i]){
            comp_cnt++;
            dfs(i,comp_cnt);
        }
    }

    map<int,vector<int>>mp;
    for(int i=1;i<=n;i++){
        mp[vis[i]].pb(i);
    }

   for(auto [id, v] : mp){
    for(auto x : v) cout << x << " ";
    cout << "\n";
}



}




signed main() { 
    fastio;
    int t = 1;
    cin >> t;   
    while (t--) solve();
}        