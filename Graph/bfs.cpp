#include <bits/stdc++.h>
using namespace std;
#define int long long
#define F first
#define S second
#define endl '\n'

int n, m;
vector<string> arr;
vector<vector<int>> dis;
vector<vector<bool>> vis;
vector<vector<pair<int,int>>> par; 

int dx[] = {1, 0, -1, 0};
int dy[] = {0, 1, 0, -1};

bool check(int x, int y) {
    return (x >= 0 && x < n && y >= 0 && y < m && arr[x][y] != '#');
}


vector<pair<int,int>> getPath(pair<int,int> target) {
    vector<pair<int,int>> path;
    if (dis[target.F][target.S] == -1) return path;

    pair<int,int> cur = target;
    while (cur != make_pair(-1LL,-1LL)) {
        path.push_back(cur);
        cur = par[cur.F][cur.S];
    }
    reverse(path.begin(), path.end());
    return path;
}


void bfs(pair<int,int> st) {
    queue<pair<int,int>> q;
    dis.assign(n, vector<int>(m, -1));
    vis.assign(n, vector<bool>(n, false));
    par.assign(n, vector<pair<int,int>>(m, {-1,-1}));

    dis[st.F][st.S] = 0;
    vis[st.F][st.S] = true;
    q.push(st);

    while (!q.empty()) {
        auto pos = q.front(); q.pop();

        for (int k = 0; k < 4; k++) {
            int nx = pos.F + dx[k];
            int ny = pos.S + dy[k];

            if (check(nx, ny) && !vis[nx][ny]) {
                vis[nx][ny] = true;
                dis[nx][ny] = dis[pos.F][pos.S] + 1;
                par[nx][ny] = pos; 
                q.push({nx, ny});
            }
        }
    }
}

void solve(){
  


}
signed main(){

    int t;
    t=1;
    //cin>>t;
    while(t--) solve();

}