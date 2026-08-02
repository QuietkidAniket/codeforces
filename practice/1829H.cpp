/**
 *    author: Anicetus_7
 *    created: 2026-03-24 21:43:26
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());


void Solve(){
  int n; cin>>n;
  int k; cin>>k;
  vector<int> a(n); for(auto& x : a)cin>> x;

  vector<vector<int>> dp(n+1, vector<int>(64,0));
  
  for(int i =1; i <=n; i++){
    for(int t= 0; t< 64; t++){
      // take 
      dp[i][t&a[i-1]] += dp[i-1][t];
      // not take
      dp[i][t] += dp[i-1][t];
      dp[i][t] %= MOD;
      dp[i][t&a[i-1]] %= MOD;
    }
    dp[i][a[i-1]] += 1;
    dp[i][a[i-1]] %= MOD;
  }
  int cnt= 0;
  for(int i = 0; i< 64; i++){
    if(__builtin_popcount(i) == k)cnt += dp[n][i], cnt %= MOD;
  }
  cout << cnt << endl;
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