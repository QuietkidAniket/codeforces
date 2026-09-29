/**
 *    author: Anicetus_7
 *    created: 2026-08-28 18:02:56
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
  // int n;cin>>n;
  auto sum = [&](int a){
    int m = a%4;
    if(m == 0){
      return a;
    }else if(m == 1){
      return 1ll;
    }else if(m == 2){
      return a + 1;
    }else{
      return 0ll;
    }
  };

  auto get = [&](int a, int b){
    return ((sum(b) xor sum(a-1)) %MOD) * (a *b) %MOD;
  };

  debug(3,4, get(3,4));
  debug(3,5, get(3,5));
  debug(3,6, get(3,6));
  debug(3,7, get(3,7));
  debug(3,8, get(3,8));
  debug(4,5, get(4,5));
  debug(4,6, get(4,6));
  debug(4,7, get(4,7));
  debug(4,8, get(4,8));
  debug(6,7, get(6,7));
  debug(6,8, get(6,8));
  int ans = 6+ get(4,5) +get(6,7) + get(3,4);
  cout << ans <<endl;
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
