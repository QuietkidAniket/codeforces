/**
 *    author: Anicetus_7
 *    created: 2026-06-19 10:54:10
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
  vector<set<int>> adj(n+1);
  for(int i =0 ;i<n-1; i++){
    int u, v; cin>>u>>v;
    adj[u].insert(v);
    adj[v].insert(u);
  }

  vector<pair<int,int>> removed_edges;

  function<void(int,int)> remove_edges= [&](int nd, int par){
    vector<int> children;
    for(int ad : adj[nd]){
      if(ad == par)continue;
      children.push_back(ad);
    }
    for(int ad : children){
      if(ad == par)continue;
      remove_edges(ad, nd);
    }
    children.clear();
    int n_children = (int)adj[nd].size() - (par != 0);
    if(n_children > 2){
      // remove the parent to nd edge
      if(par != 0){
        adj[par].erase(nd);
        adj[nd].erase(par);
        removed_edges.push_back({nd, par});
      }
      
      // remove some n_chilren-2 edges
      int cnt =n_children-2;
      for(int ad : adj[nd]){
        children.push_back(ad);
      }
      for(int ad: children){
        if(cnt <= 0)break;
        if(par == ad){
          continue;
        }
        adj[nd].erase(ad);
        adj[ad].erase(nd);
        removed_edges.push_back({nd, ad});
        cnt--;
      }
    }else if(n_children == 2 && par != 0){
      // remove the parent to nd edge
      adj[par].erase(nd);
      adj[nd].erase(par);
      removed_edges.push_back({nd, par});
    }
  };
  remove_edges(1,0);
  // debug(removed_edges);
  vector<pair<int,int>> components;
  vector<int> vis(n+1,0);
  function<void(int)> construct_components = [&](int node){
    queue<int> q;
    q.push(node);
    int nd1 = 0, nd2=0;
    while(!q.empty()){
      int nd = q.front();
      q.pop();
      vis[nd] = 1;
      if(adj[nd].size() <= 1){
        nd1 = nd1?nd1: nd;
        nd2 = nd1?nd : nd2;
      }
      for(int ad : adj[nd]){
        if(!vis[ad]){
          q.push(ad);
        }
      }
    }
    if(nd2 != 0)components.push_back({nd1, nd2});
    else components.push_back({nd1, nd1});
  };

  for(int nd =1; nd<=n;nd++){
    if(!vis[nd]){
      construct_components(nd);
    }
  }
  // debug(components);
  vector<pair<int,int>> new_edges;
  for(int i = 0; i < min((int)components.size(), (int)removed_edges.size()); i++){
    new_edges.push_back({components[i].second, components[(i+1)%(int)(components.size())].first});
  }
  assert(new_edges.size() == removed_edges.size());
  cout << new_edges.size() << endl;
  for(int i =0 ;i < new_edges.size(); i++){
    cout << removed_edges[i].first << " " << removed_edges[i].second << " ";
    cout << new_edges[i].first << " " << new_edges[i].second << '\n';
  }
  // debug(removed_edges);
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