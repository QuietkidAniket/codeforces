/**
 *    author: Anicetus_7
 *    created: 2026-06-21 13:22:55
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
  int l,r,i,k; cin>>l>>r>>i>>k;

  auto XOR = [](int x)->int{
    int m = x%4;
    switch(m){
      case 0 : return x;
      case 1 : return 1;
      case 2 : return x+1;
      case 3 : return 0;
    }
    return 0;
  };

  auto bad_xor = [&](int x, int i, int k)->int{
    if(x< k)return 0;
    int m = (x-k)>>i;
    return (XOR(m)<<i) xor ((m+1)%2? k: 0);
  };

  auto good_xor = [&](int x, int i, int k)->int{
    return XOR(x) xor bad_xor(x, i, k);
  };

  cout << (good_xor(r, i, k) xor good_xor(l-1, i, k)) << endl;
  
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