/**
 *    author: Anicetus_7
 *    created: 2026-05-06 20:19:53
**/
#include <bits/stdc++.h>

#ifndef ONLINE_JUDGE
#include <bits/debug.h>
#else 
#define debug(x) 42
#endif

using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());


void Solve(){
  int n; cin>>n;
  int a,b; cin>>a>>b;
  vector<vector<pair<int,int>>> adj(n+1);
  for(int i =0 ;i < n-1; i++){
    int u,v,w; cin>>u>>v>>w;
    adj[u].push_back({v,w});
    adj[v].push_back({u,w});
  } 
  set<int> around_a, around_b;
  function<void(int, int , int, set<int>&, int)> dfs_a = [&](int nd, int par, int sum, set<int>& st,const  int dest){
    st.insert(sum);
    for(auto& [ad, w] : adj[nd]){
      if(par == ad)continue;
      if(ad == dest)continue;
      dfs_a(ad, nd, sum^w, st, dest);
    }
  };
  function<void(int, int , int, set<int>&, int)> dfs_b = [&](int nd, int par, int sum, set<int>& st,const  int dest){
    if(b != nd)st.insert(sum);
    for(auto& [ad, w] : adj[nd]){
      if(par == ad)continue;
      dfs_b(ad, nd, sum^w, st, dest);
    }
  };

  dfs_a(a, 0, 0, around_a, b);
  dfs_b(b, 0, 0, around_b, a);
  debug(around_a);
  debug(around_b);
  for(int x: around_b){
    if(around_a.count(x)){
      cout <<"YES\n";
      return;
    }
  }
  cout << "NO\n";
  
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