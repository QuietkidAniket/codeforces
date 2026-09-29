/**
 *    author: Anicetus_7
 *    created: 2026-08-17 20:08:03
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
  vector<string> a(n);
  for(auto& x : a)cin>> x;
  set<char> st;
  for(int i= 0 ;i <n; i++){
    st.insert(toupper(a[i][0]));
  }
  int f =0;
  for(int i =0 ; i <m; i++){
    string s; cin>>s;
    for(char c: s){
      if(!st.count(c)){
        f = 1;
      }
    }
  }
  if(f){
    cout << "NO\n";
  }else cout << "YES\n";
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