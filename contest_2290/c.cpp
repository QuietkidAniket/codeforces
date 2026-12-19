/**
 *    author: Anicetus_7
 *    created: 2026-11-12 20:19:32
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
  int n ;cin>>n; 
  map<int,int> mp;
  vector<int> a(n); for(auto& x : a){cin>> x; mp[x]++;}
  int cnt =0 ;

  vector<int> b,c;
  for(auto& [x,f] : mp){
    b.push_back(x);
    cnt += min(2ll, f);
    f--;
    while(f >0)c.push_back(x), f--;
  }

  cout << cnt <<"\n";
  for(int x: b)cout << x << " ";
  reverse(c.begin(), c.end());
  for(auto x : c)cout << x << " ";
  cout << '\n';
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