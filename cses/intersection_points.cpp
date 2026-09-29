/**
 *    author: Anicetus_7
 *    created: 2026-08-20 20:19:09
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
#define MAX (int)(1e6)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
struct fenwick{
  vector<int> pref;
  int n;
  fenwick(int n_): n(n_){
    pref.resize(n+2, 0);
  }

  void update(int idx, int val){
    for(;idx<= n; idx+= idx&(-idx)){
      pref[idx] += val;
    }
  }
  int query(int idx){
    int sum =0;
    for(; idx > 0; idx -= idx&(-idx)){
      sum+= pref[idx];
    }
    return sum;
  }
};

void Solve(){
  int n; cin>>n;
  vector<tuple<int,int,int,int>> vec;

  for(int i=0; i<n; i++){
    int x1,y1, x2, y2; cin>>x1>>y1>>x2>>y2;
    if(y1== y2)vec.emplace_back(y1, 2, x1, x2);
    else{
      vec.emplace_back(y1, 1, x1, 1);
      vec.emplace_back(y2, 3, x1, 1);
    }
  }

  sort(vec.begin(), vec.end());
  fenwick tree(MAX*2 + 2);

  int ans =0;
  for(int i=0;i< vec.size(); i++){
    auto [y, type, x1, x2] = vec[i];
    x1 += MAX;
    x2 += MAX;
    if(type == 2){
      ans += tree.query(x2) - tree.query(x1-1);
    }else if(type == 1){
      tree.update(x1, +1);
    }else{
      tree.update(x1, -1);
    }
  }   
  cout << ans << '\n';
  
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