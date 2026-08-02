/**
 *    author: Anicetus_7
 *    created: 2026-06-08 12:48:28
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
  int m,x; cin>>m>>x;
  vector<int> c(m), h(m);
  for(int i =0 ;i <m ;i++){
    cin>>c[i]>> h[i];
  }
  vector<int> dp(MAX,INF);
  int sum =0;
  dp[0] = 0;
  for(int i = 0;i <m; i++){
    sum += h[i];
    for(int j=sum; j >=h[i]; j--){
      if(dp[j-h[i]]+ c[i] <= i*x)dp[j] = min(dp[j-h[i]] + c[i], dp[j]);
    }
  }
  for(int hp = sum;hp >= 0; hp--){
    if(dp[hp] < INF){
      cout << hp << endl;
      return;
    }
  }
  cout << 0 << endl;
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