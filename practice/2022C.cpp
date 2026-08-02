/**
 *    author: Anicetus_7
 *    created: 2026-06-03 23:05:59
**/
#include <bits/stdc++.h>
// #ifndef ONLINE_JUDGE
// #include <bits/debug.h>
// #else
// #define DEBUG(x) 42 
// #endif
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
map<pair<int,int>,int> dp;
int pref[MAX][2];

void Solve(){
  int n; cin>>n;
  for(int i =1;i<= n; i++){
    char c; cin>> c;
    pref[i+1][0] = pref[i][0] + (c=='A');
  }
  for(int i =1;i<= n; i++){
    char c; cin>> c;
    pref[i+1][1] = pref[i][1] + (c=='A');
  }
  dp.clear();
  
  function<int(int,int)> f = [&](int i, int j)->int{
    if(i == 0 && j == 0){
      return 0;
    }
    if(i < 0 || j < 0){
      return -INF;
    }
    if(dp.find({i,j}) != dp.end()) return dp[{i,j}];

    int res = -INF;
    
    if(i >= 2 && j >= 1 && (j == i || j == i - 1)){
      int cells = (pref[i+1][0] - pref[i-1][0]) + (pref[j+1][1] - pref[j][1]);
      res = max(f(i-2, j-1) + (cells >= 2), res);
    }

    if(i >= 1 && j >= 2 && (i == j || i == j - 1)){
      int cells = (pref[i+1][0] - pref[i][0]) + (pref[j+1][1] - pref[j-1][1]);
      res = max(f(i-1, j-2) + (cells >= 2), res);
    }
    
    if(i >= 3 && abs(i-j)<=3){
      int cells = (pref[i+1][0] - pref[i-2][0]);
      res = max(f(i-3, j) + (cells >= 2), res);
    }
  
    if(j >= 3 && abs(i-j)<=3){
      int cells = (pref[j+1][1] - pref[j-2][1]);
      res = max(f(i, j-3) + (cells >= 2), res);
    }
    
    return dp[{i,j}] = res;
  };
  
  int ans = f(n, n);
  cout << max(0LL, ans) << endl;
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