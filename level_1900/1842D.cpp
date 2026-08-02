/**
 *    author: Anicetus_7
 *    created: 2026-07-28 11:20:07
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
  int n, m; cin>>n>>m;
  vector<vector<pair<int,int>>> adj(n+1);

  for(int i =1; i<=m; i++){
    int  u,v,w; cin>>u>>v>>w;
    adj[u].push_back({v,w});
    adj[v].push_back({u,w});
  }
  
  priority_queue<pair<int,int>> pq;
  vector<int> dist(n+1,INF);
  
  pq.push({0, 1});
  dist[1] = 0;

  while(!pq.empty()){
    auto [d, nd] = pq.top();
    d = -d;
    pq.pop();
    if(dist[nd] < d)continue;  
    for(auto& [ad, w]: adj[nd]){
      if(dist[ad] > d + w){
        dist[ad] = d+w;
        pq.push({-dist[ad], ad});
      }
    }
  }
  
  if(dist[n] == INF){
    cout << "inf" <<endl;
    return;
  }cout << dist[n] << " ";
  
  vector<vector<int>> ans;

  for(int i= 0; ;i++){
    ans.emplace_back(n+1,0);

    int mn =INF;
    for(int j= 1; j <=n; j++){
      if(dist[j] == 0 && j!=n){
        ans[i][j] = 1;
      }else mn = min(mn, dist[j]);
    }
    ans[i][0] = mn;
    if(mn == 0){
      ans.pop_back();
      break;
    }
    for(int j = 2; j<=n; j++){
      if(dist[j] != 0)dist[j] -= mn;
    }
  }

  cout <<ans.size() << endl;
  for(auto& vec: ans){
    for(int i =1; i<=n;i++)cout << vec[i] <<"";
    cout << " "<< vec[0]<< endl;
  }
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