/**
 *    author: Anicetus_7
 *    created: 2026-07-27 19:09:38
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
// const vector<int> z = {1,2,3,4,5,6};
void Solve(){
  int n = 6;

  vector<int> a(n);
  for(auto& x : a)cin>> x;
  auto merge = [](vector<int>& a, vector<int>& b)->vector<int>{
    vector<int> c(6);
    int ptr =0;
    int i =0, j = 0;
    while(i < 3 && j < 3){
      if(a[i] < b[i])c[ptr++] = a[i++];
      else c[ptr++] = b[j++];
    }
    while(i <3)c[ptr++] =a[i++];
    while(j < 3)c[ptr++] = b[j++];
    return c;
  };
  int f = 0;
  for(int s = 1; s < (1<<6); s++){
    if(__builtin_popcount(s) == 3){
      vector<int> x,y; 
      for(int bit =0; bit < 6; bit++){
        if(s&(1<<bit))x.push_back(a[bit]);
        else y.push_back(a[bit]);
      }
      vector<int> res = merge(x,y);
      if( res== a){
        // debug(a,x,y);
        // break;
        f = 1;
        break;
      }
    }
  }
  if(!f)debug(a);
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