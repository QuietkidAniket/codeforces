/**
 *    author: Anicetus_7
 *    created: 2026-06-19 06:02:53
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
  for(int i =0 ;i< n-1; i++){
    int u,v; cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  vector<vector<int>> dp(n+1,vector<int>(2,0));
  function<void(int, int)> f = [&](int nd, int par)->void{
    for(int ad : adj[nd]){
      if(ad == par)continue;  
      f(ad, nd);
      dp[nd][0] += max(dp[ad][0], dp[ad][1]);
    }
    for(int ad : adj[nd]){
      if(ad == par)continue;  
      dp[nd][1] = max(dp[nd][0]+ dp[ad][0] +1- max(dp[ad][0], dp[ad][1]), dp[nd][1]);
    }
  };
  f(1,0);
  cout << max(dp[1][1], dp[1][0]) << endl;
  
}


//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  // cin>> t;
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