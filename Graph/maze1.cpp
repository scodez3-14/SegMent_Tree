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

void modadd(ll &a,ll b){
  a +=b;
  if(a>M){
    a -=M;
  }
}

void solve(){

  // one souce one exit and no monster 
  // bfs -> from source shortest path to evey node
  // bfs(x) gives shortest paths to each node from x
  // if there is a mosnter if d(s,E) <d(M,E);
  // 
  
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
  

  
