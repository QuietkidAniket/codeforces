/**
 *    author: Anicetus_7
 *    created: 2026-08-04 20:31:54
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
  string a; cin>>a;
  string b; cin>>b;
  vector<int> even(2,0), odd(2,0);
  for(int i =0;i < n; i++){
    if(i&1)odd[(a[i]-'0')%2]++;
    else even[(a[i]-'0')%2]++;
  }
  for(int i =0;i < n; i++){
    if(i&1)odd[(b[i]-'0')%2]--;
    else even[(b[i]-'0')%2]--;
  }
  if(odd[0] == 0 && odd[1] == 0 && even[1] == 0 && even[0] == 0)cout << "YES\n";
  else cout << "NO\n";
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