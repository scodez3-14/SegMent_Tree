#include <bits/stdc++.h>
using namespace std;

#define int long long
const int N = 1e5 + 5;
const long long NEG_INF = -1e18;

int a[N];

struct node {
    long long totsum, lsum, rsum, msum;
    node(long long val = 0) {
        totsum = val;
        lsum = rsum = msum = val;
    }
};

node tree[4 * N];

node merge(node L, node R) {
    node res;
    res.totsum = L.totsum + R.totsum;
    res.lsum = max(L.lsum, L.totsum + R.lsum);
    res.rsum = max(R.rsum, R.totsum + L.rsum);
    res.msum = max({L.msum, R.msum, L.rsum + R.lsum});
    return res;
}

void build(int idx, int l, int r) {
    if (l == r) {
        tree[idx] = node(a[l]);
        return;
    }
    int mid = (l + r) / 2;
    build(idx * 2, l, mid);
    build(idx * 2 + 1, mid + 1, r);
    tree[idx] = merge(tree[idx * 2], tree[idx * 2 + 1]);
}

void update(int idx, int l, int r, int pos, int val) {
    if (l == r) {
        a[l] = val;
        tree[idx] = node(val);
        return;
    }
    int mid = (l + r) / 2;
    if (pos <= mid) update(idx * 2, l, mid, pos, val);
    else update(idx * 2 + 1, mid + 1, r, pos, val);
    tree[idx] = merge(tree[idx * 2], tree[idx * 2 + 1]);
}

node query(int idx, int l, int r, int ql, int qr) {
    if (ql > r || qr < l) return node(NEG_INF); // no overlap
    if (ql <= l && r <= qr) return tree[idx];
    int mid = (l + r) / 2;
    node L = query(idx * 2, l, mid, ql, qr);
    node R = query(idx * 2 + 1, mid + 1, r, ql, qr);
    if (L.totsum == NEG_INF) return R;
    if (R.totsum == NEG_INF) return L;
    return merge(L, R);
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; i++) cin >> a[i];

    build(1, 0, n - 1);

    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << query(1, 0, n - 1, l, r).msum << "\n";
    }
}
