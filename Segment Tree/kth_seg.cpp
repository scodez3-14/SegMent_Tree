#include <bits/stdc++.h>
using namespace std;

#define int long long

const int MAXN = 100000 + 5;
int a[MAXN];

struct Node {
    int x;
    Node(int v = 0) : x(v) {}
};

Node seg[4 * MAXN];

Node merge(Node a, Node b) {
    return Node(a.x + b.x);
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

void insert(int idx, int l, int r, int val) {
    if (l == r) {
        seg[idx].x += 1;
        return;
    }
    int mid = (l + r) / 2;
    if (val <= mid)
        insert(2 * idx, l, mid, val);
    else
        insert(2 * idx + 1, mid + 1, r, val);

    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

void remove(int idx, int l, int r, int val) {
    if (l == r) {
        if (seg[idx].x > 0) seg[idx].x -= 1;
        return;
    }
    int mid = (l + r) / 2;
    if (val <= mid)
        remove(2 * idx, l, mid, val);
    else
        remove(2 * idx + 1, mid + 1, r, val);

    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

int findkth(int idx, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) / 2;
    if (k <= seg[2 * idx].x)
        return findkth(2 * idx, l, mid, k);
    else
        return findkth(2 * idx + 1, mid + 1, r, k - seg[2 * idx].x);
}

void solve() {
    int n = 10;
    build(1, 1, n);
    insert(1, 1, n, 3);
    insert(1, 1, n, 5);
    insert(1, 1, n, 7);
    cout << findkth(1, 1, n, 2) << "\n"; // should print 5
    remove(1, 1, n, 5);
    cout << findkth(1, 1, n, 2) << "\n"; // should print 7
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}
