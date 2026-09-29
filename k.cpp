/**
 *    author: Anicetus_7
 *    created: 2026-08-28 15:56:04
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
#define MOD (int)(998244353)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  int n;cin>>n;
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
  int ans =0;
  if(n == 1){
    ans = 0;
  }else if(n==2){
    ans = 6;
  }else if(n==3){
    ans = 6;
  }else{
    // ans= get(n-1, n) + 5;
    for(int i =4; i<=n ;i+=4){
      ans += get(i-1, i);
      ans %= MOD;
    }
    // if(n&1){
    //   ans = max(get(n-))
    // }
  }
  cout << ans%MOD << "\n";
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