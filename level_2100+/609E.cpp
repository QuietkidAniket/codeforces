/**
 *    author: Anicetus_7
 *    created: 2026-07-21 11:15:48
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

class DisjointSet{
  private:
  int n; 
  vector<int> par, sz; // 1 indexed
  public:
  DisjointSet(int n_){
    n = n_;
    par.resize(n);
    iota(par.begin(), par.end(),0);
    sz.resize(n,1);
  }

  int find(int u){
    return par[u] = (u== par[u] ? u : find(par[u]));
  }

  void unite(int u, int v){
    int par_u = find(u);
    int par_v = find(v);

    if(sz[par_u] > sz[par_v]){
      par[par_v] = par_u;
      sz[par_u] += sz[par_v];
    }else{
      par[par_u] = par_v;
      sz[par_v] += sz[par_u];
    }
  }
};

void Solve(){
  int n; cin>>n;
  int m; cin>>m;
  vector<vector<int>> adj(n+1);
  map<pair<int,int>,int> dist;
  vector<tuple<int,int,int>> edges_orig(m);
  vector<tuple<int,int,int>> edges(m);

  for(int i = 0 ; i <m; i++){
    int u,v,w; cin>>u>>v>>w;
    edges_orig[i] = edges[i] =  {w,u,v};
  }

  // kruskal 
  sort(edges.begin(), edges.end());

  DisjointSet dsu(n+1);
  int n_edges= 0, tot = 0;
  for(int i =0 ; i <m; i++){
    auto [w,u,v] = edges[i];
    if(dsu.find(u) != dsu.find(v)){
      dsu.unite(u,v);
      adj[u].push_back(v);
      adj[v].push_back(u);
      dist[{u,v}] =w;
      dist[{v,u}] =w;
      tot+= w;
      if(++n_edges == n-1)break;
    }
  }
  vector<vector<pair<int,int>>> lift(n+1, vector<pair<int,int>>(18));
  vector<int> depth(n+1,0);

  function<void(int,int)> dfs = [&](int node, int par){
    lift[node][0] = {par, dist[{node, par}]};
    for(int bit= 1; bit < 18; bit++){
      auto [anc, mx_edge1] = lift[node][bit-1];
      auto mx_edge2 = lift[anc][bit-1].second;
      lift[node][bit] =  {lift[anc][bit-1].first, max(mx_edge1 , mx_edge2)};
    }

    for(int ad : adj[node]){
      if(ad == par)continue;
      depth[ad] = depth[node] + 1;
      dfs(ad, node);
    }
  };

  dfs(1,0);

  auto max_edge = [&](int u, int v){
    if(depth[u] < depth[v])swap(u,v);
    if(u == v)return 0ll;

    int diff = depth[u]- depth[v];
    int mx_edge = 0;
    for(int bit = 17; bit >= 0; bit--){
      if(diff&(1<<bit)){
        mx_edge = max(mx_edge, lift[u][bit].second);
        u= lift[u][bit].first;
      }
    }
    if(u == v)return mx_edge;

    for(int bit = 17; bit >=0 ;bit--){
      if(depth[u]>= (1<<bit) && lift[u][bit].first != lift[v][bit].first){
        mx_edge = max(mx_edge, lift[u][bit].second );
        mx_edge = max(mx_edge, lift[v][bit].second );
        u = lift[u][bit].first;
        v = lift[v][bit].first;
      }
    }
    mx_edge = max(mx_edge,lift[u][0].second);
    mx_edge = max(mx_edge,lift[v][0].second);

    return mx_edge;
  };


  for(int i =0 ;i <m; i++){
    auto [w,u,v] = edges_orig[i];
    int mx_edge = max_edge(u,v);
    cout << tot + w - mx_edge << endl;
  }   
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