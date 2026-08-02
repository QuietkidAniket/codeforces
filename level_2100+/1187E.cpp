/**
 *    author: Anicetus_7
 *    created: 2026-06-20 10:25:34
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

void Solve(){
  int n; cin>>n;
  vector<vector<int>> adj(n+1);

  for(int i=1; i<n; i++){
    int u, v; cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  } 
  vector<int> sz(n+1,0);
  vector<int> dp(n+1,0);
  // lets assume one arbitrary root for the first bottom up traversal : node 1
  function<void(int,int)> up_dfs = [&](int nd, int par){
    sz[nd] += 1;
    for(int ad: adj[nd]){
      if(ad == par)continue;
      up_dfs(ad, nd);
      sz[nd] += sz[ad];
    }
    dp[1] += sz[nd]; 
  };
  
  up_dfs(1,0); 
  int ans = 0;
  
  // delta = - sz[ad]  + (N-sz[ad])
  function<void(int,int)> down_dfs = [&](int nd, int par){
    if(nd!=1)dp[nd] = dp[par] + n - 2*sz[nd];
    ans = max(dp[nd], ans);
    for(int ad: adj[nd]){
      if(ad == par)continue;
      down_dfs(ad, nd);
    }
  };
  down_dfs(1, 0);
  cout << ans << endl;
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