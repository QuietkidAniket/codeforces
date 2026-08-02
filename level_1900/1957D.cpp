/**
 *    author: Anicetus_7
 *    created: 2026-07-11 11:55:16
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
  vector<int> a(n+1); 
  for(int i=1 ;i<=n;i++)cin>>a[i];
  vector<vector<int>> pref(n+2, vector<int>(64, 0));
  int cur_xor =0;
  for(int i =1; i <=n; i++){
    cur_xor ^= a[i];
    for(int bit = 0; bit < 64; bit++){
      pref[i][bit] = pref[i-1][bit];
      if(cur_xor&(1ll<<bit))pref[i][bit]++;;
    }
  }
  int ans =0;
  for(int y = 1; y<= n; y++){
    int msb = 63- __builtin_clzll(a[y]);
    // from 1 to y-1
    int ones_left = pref[y-1][msb];
    int zeros_left = y - ones_left;

    // from y to n
    int ones_right = pref[n][msb]- pref[y-1][msb];
    int zeros_right = (n - y+1) - ones_right;

    ans += ones_left * ones_right;
    ans += zeros_left * zeros_right;
  } 
  cout <<ans << endl;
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