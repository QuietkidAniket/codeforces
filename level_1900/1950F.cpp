/**
 *    author: Anicetus_7
 *    created: 2026-07-12 22:46:32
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
  int n;cin>>n;
  vector<string> g(n), w(n);
  for(int i =0 ;i < n; i++){
    cin>>g[i]>>w[i];
  }
  vector<vector<bool>> adj(n+1, vector<bool>(n+1,false));

  for(int i =0 ;i <n; i++){
    for(int j = i+1; j <n; j++){
      if(g[i] == g[j] || w[i] == w[j]){
        adj[i][j] = adj[j][i] = true;
      }
    }
  }

  int lim = (1<<n);
  vector<vector<bool>> dp(lim, vector<bool>(n,0));

  // Base case : all single elements are good
  for(int i =0 ;i <n; i++){
    dp[1<<i][i] = true;
  }

  int ans =0  ;

  for(int s = 0; s< lim; s++){
    for(int i=0; i < n; i++){
      if(dp[s][i]){
        int cnt = __builtin_popcountll(s);
        ans = max(ans, cnt);

        // next states:
        for(int j = 0; j < n; j++ ){
          if(!(s&(1<<j))&& adj[i][j]){
            dp[s | (1<<j)][j] = true;
          }
        }
      }
    }
  }

  cout << n - ans << endl;
  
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