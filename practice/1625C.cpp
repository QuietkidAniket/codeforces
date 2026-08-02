/**
 *    author: Anicetus_7
 *    created: 2026-03-29 17:22:52
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  int n,l,k; cin>>n>>l>>k;
  struct em{ int x, lim; };
  vector<em> a(n+1);
  for(int i =0 ;i <n; i++){
    cin>>a[i].x;
  }
  for(int i =0 ;i <n; i++){
    cin>>a[i].lim;
  }
  a[n] = {l, INF};

  vector<vector<int>> dp(n+1, vector<int>(k+1,INF)); // dp[i][j] -> min time to reach stop i after j removals of stops
  dp[0][0]= 0;
  for(int i =1;i<= n ;i++){
    for(int j = 0; j <= k; j++){
      int mn = INF;
      for(int l =0;l < i; l++){
        int skip = i-l-1;
        if(j-skip >=0){
          mn = min(mn, dp[l][j-skip] + (a[i].x-a[l].x)*a[l].lim );
        }
      }
      dp[i][j] = mn;
    }
  }
  int ans = INF;
  for(int i =0;i <=k ;i++){
    ans = min(ans, dp[n][i]);
  }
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