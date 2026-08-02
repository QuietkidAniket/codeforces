/**
 *    author: Anicetus_7
 *    created: 2026-05-28 18:58:01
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
  int k; cin>>k;
  vector<vector<int>> adj(n+1);
  for(int i =0; i <n-1; i++){
    int u,v; cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  vector<vector<int>> dp(n+1, vector<int>(k+1,0));
  int ans = 0;
  function<void(int,int)> f = [&](int node, int par){
    dp[node][0] = 1;
    for(int ad : adj[node]){
      if(ad == par)continue;
      f(ad, node);
      for(int j = 1; j <=k; j++){
        ans += dp[ad][j-1] * dp[node][k-j];
      }
      for(int j =1; j <=k; j++){
        dp[node][j] += dp[ad][j-1];
      }
    }
   
  };
  f(1,0);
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