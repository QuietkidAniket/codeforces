/**
 *    author: Anicetus_7
 *    created: 2026-11-28 17:35:30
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
  int n;cin>>n; int m ; cin>>m;
  vector<int> inv(101,0);
  vector<int> a(n+1); 

  for(int i =1;i <=n; i++){
    int x; cin>>x;
    inv[x] = i;
    a[i] = x;
  }


  for(int i =0 ;i < m; i++){
    int x, y; cin>>x>>y;
    int idx = inv[x];
    a[idx] = y;
    inv[y] = idx;
  }
  sort(a.begin(), a.end());
  for(int i =1; i<=n; i++){
    cout << a[i] << " ";
  }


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