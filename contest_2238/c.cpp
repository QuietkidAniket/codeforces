/**
 *    author: Anicetus_7
 *    created: 2026-06-28 20:36:40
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
  vector<vector<int>> adj(n+1);
  for(int u =2; u<=n; u++){
    int v; cin>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  vector<int> level(1,1);

  // queue<int> q;
  // q.push(1);
  // vector<int> vis(n+1,0);
  // while(!q.empty()){
  //   int sz = q.size();
  //   level.push_back(0);
  //   while(sz--){
  //     int nd = q.front();
  //     q.pop();
  //     vis[nd] = 1;
  //     for(int ad : adj[nd]){
  //       if(vis[ad])continue;
  //       level.back()++;
  //       q.push(ad);
  //     }
  //   }
  // }
  // debug(level);

  // vis.assign(n+1,0);
  // q.push(1);
  // int cur = 1;
  // int res = 0;
  // unordered_set<int> st;
  // for(int i =1; i<=n ;i++)st.insert(i);
  // while(!q.empty()){
  //   int sz = q.size();
  //   while(sz--){
  //     int nd = q.front();
  //     q.pop();
  //     vis[nd] = 1;
  //     vector<int> children;
  //     for(int ad : adj[nd]){
  //       if(vis[ad])continue;
  //       q.push(ad);
  //       children.push_back(ad);
  //     }
  //     // debug(cur, nchild);
  //     if(level[cur] > children.size() && children.size() > 0 && level[cur] > 0){
  //       res++;
  //       for(int child : children)st.erase(child);
  //     }
  //   }
  //   cur++;
  // }
  
  // for(int x : level){
  //   res += (x > 1);
  // }
  int res =0;
  function<int(int,int,int)> dfs = [&](int nd,int par,int cur){
    int m1 = -1, m2 = -1;
    int mx = cur;
    for(int ad : adj[nd]){
      if(ad ==par)continue;
      int depth = dfs(ad, nd, cur+1);
      mx = max(depth, mx);
      if(depth > m1){
        m2 = m1;
        m1 = depth;
      }else if(depth > m2){
        m2 = depth;
      }
    }
    if(m2 != -1)res+= (m2-cur);
    return mx;
  };
  dfs(1,0,0);
  cout << (res+n) <<endl; 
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