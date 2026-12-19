/**
 *    author: Anicetus_7
 *    created: 2026-11-28 17:53:29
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
#define MAX (int)(6001)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

struct monster{
  int l ,  p;
  monster(int l_=0, int p_=0): l(l_), p(p_){}
};

void Solve(){
  int n; cin>>n;
  vector<monster> a(n);
  for(int i = 0; i <n; i++){
    int x, y; cin>>x>>y;
    a[i] = {x,y};
  }

  int dest = a[n-1].l;
  if(dest > n){
    cout << "-1 \n";
    return;
  }
  // dp{index, level} = cost to get at that level given we observed subarray [0, i]
  vector<vector<int>> dp(n, vector<int>(dest+1,INF));
  for(int i =0 ;i <n; i++){
    dp[i][1] = 0;
  }
  if(a[0].l == 1 && dest >= 2)dp[0][2] = a[0].p;

  for(int i =1; i <n-1; i++){
    for(int l = 2; l <= dest; l++){
      // skip
      dp[i][l] =  dp[i-1][l];
      // take for reaching  level l 
      if(a[i].l <= l-1  && dp[i-1][l-1] != INF ){
        dp[i][l] = min(dp[i][l], dp[i-1][l-1] + a[i].p);
      }
    }
  }
  int ans = (n==1) ? dp[0][dest] :  dp[n-2][dest];

  if(ans == INF)cout << "-1 \n";
  else cout << ans +  a[n-1].p << "\n";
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