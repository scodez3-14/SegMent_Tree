 #include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr);
#define ll long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'
#define M 1000000007  


#define deb(...) logger(#__VA_ARGS__, __VA_ARGS__)
template<typename ...Args>
void logger(string vars, Args&&... values) {
    cout << vars << " = ";
    string delim = "";
    (..., (cout << delim << values, delim = ", "));
    cout<<endl;
}

class DSU {
public:
    vector<int> parent, rankv;

    DSU(int n){
        parent.resize(n);
        rankv.resize(n,0);
        for(int i=0;i<n;i++) parent[i]=i;
    }

    int find(int x){
        if(parent[x]!=x){
            parent[x]=find(parent[x]);
        }
        return parent[x];
    }

    void unite(int a,int b){
        int ra=find(a);
        int rb=find(b);

        if(ra==rb) return;

        if(rankv[ra]<rankv[rb]){
            parent[ra]=rb;
        } 
        else if(rankv[ra]>rankv[rb]){
            parent[rb]=ra;
        } 
        else{
            parent[rb]=ra;
            rankv[ra]++;
        }
    }
};


void modadd(ll &a,ll b){
  a +=b;
  if(a>M){
    a -=M;
  }
}

void solve(){ 
  
}

int main() {
    fastio;
    
    int t = 1;
    // cin >> t;
    while (t--) {
       solve(); 
    }

    return 0;
}
  

  
