/**
 *    author: Anicetus_7
 *    created: 2026-06-29 22:41:27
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
  int n;cin>>n;
  vector<int> a(n);

  for(auto& x : a)cin>> x;
  
  // dp[k] -> minimum ending value of the increasing subsequence with xor sum = k
  vector<int> dp(512,INF); 

  dp[0] = -1;


  for(int i =0 ;i <n; i++){
    for(int k = 0; k< 512; k++){
      if(dp[k] < a[i]){
        int nk =  k ^ a[i];
        dp[nk] = min(dp[nk], a[i]);
      }
    }
  }
  
  vector<int> ans;
  for(int k =0 ; k<  512; k++){
    if(dp[k] ! = INF){
      ans.push_back(k);
    }
  }

  for(int x: ans)cout << x << " ";
  cout << endl;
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