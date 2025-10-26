#include <bits/stdc++.h>
using namespace std;

#define int long long
#define fastio ios::sync_with_stdio(false); cin.tie(0);

const int N = 1e5 + 5;
int a[N];

struct node {
    int x;
    node(int val = 0) : x(val) {}
};

node tree[4 * N];

int n_global;

node merge(node a, node b, int level) {
    if (level % 2 == 1) 
        return node(a.x | b.x);
    else
        return node(a.x ^ b.x);
}

void build(int idx, int l, int r, int level) {
    if (l == r) {
        tree[idx] = node(a[l]);
        return;
    }
    int mid = (l + r) / 2;
    build(2 * idx, l, mid, level - 1);
    build(2 * idx + 1, mid + 1, r, level - 1);
    tree[idx] = merge(tree[2*idx], tree[2*idx+1], level);
}

void update(int idx, int l, int r, int pos, int v, int level) {
    if (pos < l || pos > r) return;
    if (l == r) {
        a[l] = v;
        tree[idx] = node(v);
        return;
    }
    int mid = (l + r) / 2;
    update(2 * idx, l, mid, pos, v, level - 1);
    update(2 * idx + 1, mid + 1, r, pos, v, level - 1);
    tree[idx] = merge(tree[2*idx], tree[2*idx+1], level);
}

void solve() {
    int m;
    cin >> n_global >> m;
    int len = 1 << n_global;
    for (int i = 0; i < len; i++) cin >> a[i];

    build(1, 0, len - 1, n_global);

    while(m--) {
        int idx, val;
        cin >> idx >> val;
        idx--; 
        update(1, 0, len - 1, idx, val, n_global);
        cout << tree[1].x << "\n";
    }
}

int32_t main() {
    fastio
    solve();
    return 0;
}
