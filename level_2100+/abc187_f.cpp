/**
 *    author: Anicetus_7
 *    created: 2026-08-13 16:31:45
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
  // n <= 18
  // 2 ^n <= 3e5
  // n*n * 2^n <= 3.24 e 7 ... pass
  int n,m; cin>>n>>m;

  vector<int> adj(n+1);

  for(int i =0 ;i < m; i++){
    int u,v; cin>>u>>v;
    adj[u] |=  (1<<(v-1));
    adj[v] |=  (1<<(u-1));
  } 
  
  vector<int> dp(1<<n,INF); 
  for(int s =1; s < (1<<n); s++){
    int mask = s;
    int f =0;
    for(int nd = 1; nd<= adj.size()-1 ;nd++){
      if(s&(1<<(nd-1))){
        if((adj[nd] & mask) != (mask^ (1<<(nd-1)))){
          f = 1;
          break;
        }
      }
    }
    if(!f){
      dp[s] = 1;
    }
  }
  
  for(int s =1; s < (1<<n); s++){
    for(int sub = s; sub > 0; sub = (sub-1)&s){
      dp[s] = min(dp[s], dp[sub] + dp[s^sub]);
    }
  }
  cout << dp[(1<<n)- 1] << endl;
  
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