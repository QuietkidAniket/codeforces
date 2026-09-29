/**
 *    author: Anicetus_7
 *    created: 2026-08-17 20:45:14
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
  vector<vector<int>> adj(n+1);
  vector<int> par(n+1);
  for(int i =2; i <=n; i++){
    int u; cin>>u;
    adj[u].push_back(i);
    par[i] = u;
    // adj[u].push_back(i);
  }
  int m; cin>>m;
  set<int> cameras;
  for(int i=0;i  <m; i++){
    int x; cin>>x;
    cameras.insert(x);
  }

  set<int> ans;
  function<void(int,int)> f= [&](int nd,int done){
    if(done && cameras.count(nd))ans.insert(nd);
    for(int ad: adj[nd]){
      f(ad, done || (cameras.count(nd)));
    }
  };
  f(1,0);
  int flag = 0;
  vector<int> answer;
  for(int cam : cameras){
    if(!ans.count(cam) && !flag){
      flag = 1;
      continue;
    }
    answer.push_back(cam);
  }
  cout << answer.size() << ' ';
  for(auto& x : answer)cout << x << " ";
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