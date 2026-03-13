// we can think of like that all source nodes are connected to a
// imaginary node, So we can run a normal BFS
// from that imaginary node.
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
vector<pair<int,int>> sources;
vector<vector<pair<int,int>>> par;


int dx[] = {1, 0, -1, 0};
int dy[] = {0, 1, 0, -1};


bool check(int x, int y) {
    return (x >= 0 && x < n && y >= 0 && y < m && arr[x][y] != '#');
}

void multi_source_bfs() {
    queue<pair<int,int>> q;
    dis.assign(n, vector<int>(m, -1));
    vis.assign(n, vector<bool>(m, false));
    par.assign(n, vector<pair<int,int>>(m, {-1,-1}));

    for (auto st : sources) {
        dis[st.F][st.S] = 0;
        vis[st.F][st.S] = true;
        q.push(st);
    }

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

void solve() {
    // read n, m
    // read arr
    // fill sources vector with all source positions
    multi_source_bfs();
    // now dis array contains shortest distance from nearest source
}   

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}




