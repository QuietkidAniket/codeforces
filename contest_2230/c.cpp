/**
 *    author: Anicetus_7
 *    created: 2026-05-18 20:44:41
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
  vector<int> a(n);for(auto& x : a)cin>> x;
  int f =0, s =0 ;
  for(int i =0 ; i < n; i++){
    if(a[i] > 1)f++;
    else s++;
  }
  int ans =0;
  if(f == 1){
    int res = min(a.back()/2, s);
    ans = a.back() + res;
  }else if(f >1){
    int sum= 0;
    int t= 0;
    for(int i =0 ; i < n; i++){
      if(a[i]> 1)t += (a[i] - 2)/2, sum += a[i];
    }
    ans = min(s, t) +  sum;
  }
  if(ans < 3)cout << 0<<endl;
  else cout << ans << endl;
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