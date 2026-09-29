/**
 *    author: Anicetus_7
 *    created: 2026-08-17 20:23:45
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
  int n,m; cin>>n>>m;
  vector<int> a(n); for(auto& x : a)cin>> x;
  vector<int> b(m); for(auto& x : b)cin>> x;
  // int sum1 = accumulate(a.begin(), a.end(),0ll);
  // int sum2 = accumulate(b.begin(), b.end(),0ll);
  int a1=  a[0]+n-1;
  int b1=  b[0]+m-1;
  if(a1 >= b1)cout << 1 << '\n';
  else cout << 2 << '\n';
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