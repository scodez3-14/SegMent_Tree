#include <bits/stdc++.h>
using namespace std;

#define int long long

const int MAXN = 100000 + 5;
int a[MAXN];

struct Node {
    int sum;
    Node(int v = 0) : sum(v) {}
};

Node seg[4 * MAXN];

Node merge(Node left, Node right) {
    return Node(min(left.sum , right.sum));
}

void build(int idx, int l, int r) {
    if (l == r) {
        seg[idx] = Node(a[l]);
        return;
    }
    int mid = (l + r) / 2;
    build(2 * idx, l, mid);
    build(2 * idx + 1, mid + 1, r);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

void update(int idx, int l, int r, int pos, int val) {
    if (l == r) {
        a[l] = val;
        seg[idx] = Node(val);
        return;
    }
    int mid = (l + r) / 2;
    if (pos <= mid) update(2 * idx, l, mid, pos, val);
    else update(2 * idx + 1, mid + 1, r, pos, val);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

Node query(int idx, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return Node(1e18); 
    if (ql <= l && r <= qr) return seg[idx]; 
    int mid = (l + r) / 2;
    return merge(query(2 * idx, l, mid, ql, qr),
                 query(2 * idx + 1, mid + 1, r, ql, qr));
}

void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i];
    build(1, 0, n - 1);

    while (m--) {
        int type;
        cin >> type;
        if (type == 1) {
            int i, v;
            cin >> i >> v;
            update(1, 0, n - 1, i, v);
        } else {
            int l, r;
            cin >> l >> r;
            Node res = query(1, 0, n - 1, l, r - 1);
            cout << res.sum << "\n";
        }
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}
