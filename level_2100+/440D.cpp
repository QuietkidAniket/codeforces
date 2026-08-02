/**
 *    author: Anicetus_7
 *    created: 2026-06-19 20:17:25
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
  int n,k; cin>>n>>k;

  vector<vector<int>> adj(n+1);

  for(int i=1; i<n; i++){
    int u, v; cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  } 

  vector<vector<int>> dp(n+1, vector<int>(k+1,INF)); // min number of edge removals for cnt component at node i
  function<void(int,int)> f = [&](int nd, int par){
    for(int ad : adj[nd]){
      if(par == ad)continue;
      
      for(int x= 0; x <= cnt; x++){
        int y = cnt-x;
        
      }
    }
  };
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