/**
 *    author: Anicetus_7
 *    created: 2026-07-17 21:55:42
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
  vector<int> a(n+1);
  for(int i =1 ;i <=n ;i++)cin>>a[i];
  vector<vector<int>> adj(n+1);
  for(int i= 0;i <n-1; i++){
    int u, v; cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  vector<int> sz(n+1,0);
  vector<int> dp(n+1,0);
  function<void(int,int)> dfs1 = [&](int node, int par){
    sz[node] =1;
    for(int ad : adj[node]){
      if(ad == par)continue;
      dfs1(ad, node);
      sz[node] += sz[ad];
    }
    if(node != 1)dp[1] += (sz[node])*(a[node] xor a[par]);
  };
  function<void(int,int)> dfs2 = [&](int node, int par){
    if(node != 1)dp[node] = dp[par] + (n - 2 * sz[node])*(a[node] xor a[par]);
    for(int ad : adj[node]){
      if(ad == par)continue;
      dfs2(ad, node);
    }
  };

  dfs1(1, 0);
  dfs2(1, 0);
  for(int nd =1; nd<=n ;nd++){
    cout << dp[nd] <<" ";
  }
  cout << endl;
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