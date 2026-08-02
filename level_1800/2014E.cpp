/**
 *    author: Anicetus_7
 *    created: 2026-06-07 01:14:54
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
  int n,m,h; cin>>n>>m>>h;

  vector<bool> hs(n+1, false);

  for(int i =0;i <h; i++){
    int nd; cin>>nd;
    hs[nd]= true;
  }

  vector<vector<pair<int,int>>> adj(n+1);
  for(int i =0 ;i <m; i++){
    int u,v,w; cin>>u>>v>>w;
    adj[u].push_back({v,w});
    adj[v].push_back({u,w});
  }

  vector<vector<int>> d1(n+1, vector<int>(2,INF));
  vector<vector<int>> d2(n+1, vector<int>(2,INF));

  auto dijkstra = [&](int src, vector<vector<int>>& dist){
    priority_queue<tuple<int,int,int>,  vector<tuple<int,int,int>>, greater<>> pq;

    dist[src][0] = 0;
    pq.push({0, src, 0});
    while(!pq.empty()){
      auto [_, nd, h] = pq.top();
      pq.pop();
      if(_ > dist[nd][h])continue;
      int nh = h || hs[nd];
      for(auto [ad, w] : adj[nd]){
        int nw = dist[nd][h]+ (nh?w/2 : w);
        if(nw < dist[ad][nh]){
          dist[ad][nh] = nw;
          pq.push({nw, ad, nh});
        }
      } 
    }

  };
  dijkstra(1, d1);
  dijkstra(n, d2);
  int ans = INF;

  for(int nd = 1; nd<= n; nd++){
    ans = min(max(min(d1[nd][0], d1[nd][1]), min(d2[nd][0], d2[nd][1])), ans);
  }

  cout << (ans == INF? -1 : ans) <<endl;
  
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