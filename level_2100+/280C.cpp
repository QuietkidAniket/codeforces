/**
 *    author: Anicetus_7
 *    created: 2026-08-26 17:41:56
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
  for(int i =0;i< n-1; i++){
    int u,v ;cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  vector<int> depth(n+1,0);
  depth[1] = 1;
  function<void(int,int)> dfs = [&](int node, int par){
    for(int ad : adj[node]){
      if(ad == par)continue;
      depth[ad] = depth[node] + 1;
      dfs(ad, node);
    }
  };
  dfs(1,0);

  double sum = 0;
  for(int i=1;i <=n; i++){
    sum += 1.0/depth[i];
  }
  cout << fixed << setprecision(6);
  cout << sum <<"\n";
}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){x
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