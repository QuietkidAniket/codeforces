/**
 *    author: Anicetus_7
 *    created: 2026-07-28 22:36:25
**/
#include <bits/stdc++.h>
#ifndef ONLINE_JUDGE
#include <bits/debug.h>
#else
#define DEBUG(x) 42 
#endif
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
int modPow(int base, int exp) {
  int res = 1;
  while (exp > 0) {
      if (exp & 1ll) res = (res * base) % MOD;
      base = (base * base) % MOD;
      exp >>= 1ll;
  }
  return res;
}

void Solve(){
  int n; cin>>n;
  vector<vector<int>> adj(n+1);

  for(int i =0 ;i <n-1; i++){
    int u, v; cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  vector<int> depth(n+1,1);
  int sum =0;
  function<int(int,int)> dfs = [&](int nd, int par){
    int mx_depth = depth[nd];
    for(int ad : adj[nd]){
      if(ad== par)continue;
      depth[ad] = depth[nd] + 1;
      int res = dfs(ad, nd);
      mx_depth = max(mx_depth, res);
    }
    int d= mx_depth- depth[nd]+1;
    sum += d;
    sum %= MOD;
    return mx_depth;
  };
  dfs(1,0);
  cout << modPow(2,n-1) * sum %MOD  <<endl;
}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  cin>> t;
  for(int i = 1; i <= t; i++) 
    {
        //cout << "Case #" << i << ": \n";
        Solve();
    }
  auto end = std::chrono::high_resolution_clock::now(); 
  auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin); 
  cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n"; 
  return 0;
}