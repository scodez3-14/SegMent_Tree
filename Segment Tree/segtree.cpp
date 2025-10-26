    #include <bits/stdc++.h>
    using namespace std;
    #include <ext/pb_ds/assoc_container.hpp>
    #include <ext/pb_ds/tree_policy.hpp>
    using namespace __gnu_pbds;


    #define fastio ios::sync_with_stdio(false); cin.tie(0);
    #define pb push_back
    #define int long long
    #define all(x) (x).begin(),(x).end()
    using i128 = __int128;
    #define printarr(x) for(int &i:x) cout<<i<<" "
    
    #define Yesno(x) cout<<(x?"YES\n" : "NO\n")
    #define ll long long
   

const int MOD = 1e9 + 7;

template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<int> dist(0, 1);

int N=1e5;
int a[N];
int tree[4*N];

void build(int idx, int l, int r) {
    if (l == r) {
        tree[idx] = a[l];
        return;
    }
    int mid = (l + r) / 2;
    build(idx * 2, l, mid);
    build(idx * 2 + 1, mid + 1, r);
    tree[idx] = tree[2 * idx] + tree[2 * idx + 1];
}

void update(int idx, int l, int r, int pos, int v) {
    if (pos < l || pos > r) return;
    if (l == r) {
        tree[idx] = v;
        a[l] = v;
        return;
    }
    int mid = (l + r) / 2;
    update(2 * idx, l, mid, pos, v);
    update(2 * idx + 1, mid + 1, r, pos, v);
    tree[idx] = tree[2 * idx] + tree[2 * idx + 1];
}

int query(int idx, int l, int r, int lq, int rq) {
    if (lq > r || rq < l) return 0;
    if (lq <= l && r <= rq) return tree[idx];
    int mid = (l + r) / 2;
    return query(2 * idx, l, mid, lq, rq) +
           query(2 * idx + 1, mid + 1, r, lq, rq);
}



void solve(){
    int n;
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>a[i];
    }
    build(1,0,n-1);
    int q;cin>>q;
    while(q--){
        int ch;cin>>ch;
        if(ch==1){
           int x,v;
           cin>>x>>v;
           update(1,0,n-1,x,v);
        }else{
             int l,r;cin>>l>>r;
            cout<<query(1,0,n-1,l,r);
        }
    }
}


int main(){

}