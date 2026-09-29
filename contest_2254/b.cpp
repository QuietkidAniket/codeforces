/**
 *    author: Anicetus_7
 *    created: 2026-08-04 20:11:31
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
  string s; cin>>s;
  int cnt = 1;
  for(int i =1;i < n ;i++){
    if(s[i] != s[i-1]){
      cnt++;
    }
  }
  int f =0;
  for(int i =1;i < n-1;i++){
    if(s[i] != s[i-1] && s[i] != s[i+1]){
      if(s[i+1] != s[i-1]){
        f= 1;
      }else{ f =2; break;}
    }
  }

  cout << cnt - f << endl;
  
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