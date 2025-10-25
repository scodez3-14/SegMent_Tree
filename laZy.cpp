#include <bits/stdc++.h>
using namespace std;

#define int long long

const int MAXN = 1e5 + 5;
int a[MAXN];

struct Node {
    int sum, maxr, lazy;
    Node() {
        sum = 0;
        maxr = 0;
        lazy = 0;
    }
};

Node seg[4 * MAXN];

// Merge two nodes
Node merge(Node left, Node right) {
    Node res;
    res.sum = left.sum + right.sum;
    res.maxr = max(left.maxr, right.maxr);
    return res;
}

// Push lazy updates to children
void push(int idx, int l, int r) {
    if (seg[idx].lazy) {
        seg[idx].sum = seg[idx].lazy * (r - l + 1);
        seg[idx].maxr = seg[idx].lazy;
        if (l != r) {
            seg[idx<<1].lazy = seg[idx].lazy;
            seg[idx<<1|1].lazy = seg[idx].lazy;
        }
        seg[idx].lazy = 0;
    }
}

// Build the segment tree
void build(int idx, int l, int r) {
    if (l == r) {
        seg[idx].sum = a[l];
        seg[idx].maxr = a[l];
        return;
    }
    int mid = (l + r) / 2;
    build(idx<<1, l, mid);
    build(idx<<1|1, mid+1, r);
    seg[idx] = merge(seg[idx<<1], seg[idx<<1|1]);
}

// Range update: set all values in [ql, qr] to val
void update(int idx, int l, int r, int ql, int qr, int val) {
    push(idx, l, r);
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) {
        seg[idx].lazy = val;
        push(idx, l, r);
        return;
    }
    int mid = (l + r) / 2;
    update(idx<<1, l, mid, ql, qr, val);
    update(idx<<1|1, mid+1, r, ql, qr, val);
    seg[idx] = merge(seg[idx<<1], seg[idx<<1|1]);
}

// Range query: returns sum + max in [ql, qr]
Node query(int idx, int l, int r, int ql, int qr) {
    push(idx, l, r);
    if (qr < l || r < ql) return Node(); // neutral node
    if (ql <= l && r <= qr) return seg[idx];
    int mid = (l + r) / 2;
    return merge(query(idx<<1, l, mid, ql, qr),
                 query(idx<<1|1, mid+1, r, ql, qr));
}

void solve() {

    vector<int>a={1,2,3,4,5,6};
    update(1,0,5,0,4,6);
    Node x=query(1,0,5,0,5);
    cout<<x.sum<<endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}
