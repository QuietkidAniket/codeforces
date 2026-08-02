/**
 *    author: Anicetus_7
 *    created: 2026-05-15 00:12:49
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
  int m; cin>>m;
  vector<int> a(n+2,0);

  for(int i= 1; i<=n; i++)cin>>a[i];

  int cnt=0;
  for(int i =1;i <= n; i++){
    cnt += (a[i] != a[i+1])*(i)*(n-i);
  }
  cnt+= n*(n+1)/2;
  for(int i =0 ; i <m; i++){
    int idx, val; cin>>idx>>val;

    cnt -= (a[idx] != a[idx-1]) * (n-idx+1)*(idx-1);
    cnt -= (a[idx] != a[idx+1]) * (n-idx)*idx;
    a[idx]= val;
    cnt += (a[idx] != a[idx-1])* ( n-idx+1) * (idx-1);
    cnt += (a[idx] != a[idx+1]) * (n-idx)*idx;
    cout << cnt << "\n";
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