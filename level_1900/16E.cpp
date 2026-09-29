/**
 *    author: Anicetus_7
 *    created: 2026-08-23 21:49:18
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
  vector<vector<double>> a(n, vector<double>(n,0));

  for(int i =0; i<n; i++){
    for(int j =0; j <n; j++){
      cin>>a[i][j];
    }
  }
  
  vector<double> dp(1<<n,0 );
  dp[(1<<n) - 1]= 1.0;

  vector<vector<int>> masks(n+1);
  for(int s =1; s< (1<<n); s++){
    int k =  __builtin_popcountll(s);
    masks[k].push_back(s);
  }

  for(int k = n; k>=2 ; k--){ 
    double t = 2.0 / (k*(k-1));

    for(int mask : masks[k]){
      vector<int> alive;
      for(int i =0; i <n; i++){
        if(mask & (1<<i)){
          alive.push_back(i);
        }
      }

      // ith fish eats jth fish
      for(int i :  alive){
        for(int j : alive){
          if(i == j)continue;
          int n_mask = mask^(1<<j);
          dp[n_mask] += dp[mask] * a[i][j] * t;
        }
      }
    }
  }
  cout << fixed << setprecision(6);

  for(int i=0;i< n;i++){
    cout << dp[1<<i] << ' ';
  }
  cout << endl;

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