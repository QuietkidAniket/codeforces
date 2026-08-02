/**
 *    author: Anicetus_7
 *    created: 2026-06-29 15:54:10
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
  int n; cin>>n; vector<int> a(n+1); for(int i =1; i <=n; i++)cin>>a[i];
  int m; cin>>m; vector<int> b(m+1);  for(int i =1; i <=m; i++)cin>>b[i];

  vector<int> dp(m+1,0);
  vector<int> par(m+1,0);

  for(int i =1;i <= n; i++){
    int cur =0;
    for(int j = 1;j <=m; j++){
      if(a[i] == b[j]){
        dp[j] = dp[cur]+1;
        par[j] = cur;
      }else if(b[j] <  a[i]){
        if(dp[cur] < dp[j]){
          cur = j;
        }
      }
    }
  }

  int mx =0 ;
  for(int i =1;i <= m ;i++){  
    if(dp[mx] < dp[i]){
      mx = i;
    }
  }
  cout << dp[mx] << endl;

  
  int cur = mx;
  vector<int> ans;
  while(cur != 0){
    ans.push_back(b[cur]);
    cur = par[cur];
  }

  for(auto it = ans.rbegin(); it != ans.rend(); it++)cout << *it << " ";
  if(ans.size())cout << endl;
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