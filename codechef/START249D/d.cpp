/**
 *    author: Anicetus_7
 *    created: 2026-07-29 20:16:03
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
  vector<int> a(n); for(auto& x : a)cin>> x;

  int l =0, r = n-1;
  int f = 0;
  int min_x = 0, max_x = 0;
  while(l < r ){
    int diff = abs(a[l] - a[r]);
    if(diff != 0 && diff != 2) {
      f = 1;
      break;
    }
    if(diff == 2){
      int mn = min(a[l], a[r]);
      int mx = max(a[l], a[r]);
      min_x = max(min_x, mn);
      max_x = min(max_x, mx - 1);
    }
    l++; r--;
  }
  if(f && min_x <= max_x)cout << "No\n";
  else cout << "Yes\n";
  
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