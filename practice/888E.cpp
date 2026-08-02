/**
 *    author: Anicetus_7
 *    created: 2026-07-03 00:41:58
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
  int n, m; cin>>n>>m;
  vector<int> a(n); for(auto& x : a)cin>> x;

  auto f = [&](int l, int r){
    vector<int> res;
    int len = r-l+1;
    for(int s = 0; s < (1ll<<len); s++) {
      int sum = 0;
      for(int bit = 0; bit < len; bit++){
        if(s&(1ll<<bit)){
          sum += a[l+bit];
          sum %= m;
        }
      }
      res.push_back(sum);
    }
    return res;
  };
  // 1st half
  vector<int> a1 = f(0, n/2-1);
  // 2nd half
  vector<int> a2 = f(n/2, n-1);

  sort(a2.begin(), a2.end());
  int ans =0;
  // merge both and binary search on a2 based on a1's elements
  for(int x: a1){
    int pos = upper_bound(a2.begin(), a2.end(), m-1-x) - a2.begin()-1;
    if(pos >=0){
      ans = max(ans, (a2[pos] + x)%m);
    }
  }
  cout <<ans<< endl;

  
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