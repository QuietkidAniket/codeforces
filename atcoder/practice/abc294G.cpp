/**
 *    author: Anicetus_7
 *    created: 2026-06-30 14:50:18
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

class fenwick{
  public:
  int n;
  vector<int> pref;
  fenwick(int n_){ 
    n = n_;
    pref.resize(n,0);
  }

  int query(int idx){
    int res = 0;
    for(; idx >0; idx-= idx & (-idx)){
      res+= pref[idx];
    }
    return res;
  }

  void update(int idx, int val){
    for(; idx < n; idx+= idx & (-idx)){
      pref[idx] += val;
    }
  }

};


void Solve(){
  int n;cin>>n;

  vector<vector<array<int,3>>> adj(n+1);
  for(int i =1; i <=n-1;i++){
    int u,v,w; cin>>u>>v>>w;
    adj[u].push_back({v,i,w});
    adj[v].push_back({u,i,w});
  }
  
  //  --- for LCA --- 
  vector<vector<int>> anc(n+1, vector<int>(25, 0));
  vector<int> depth(n+1,0);
  
  auto lca = [&](int u, int v){
    if(depth[u] < depth[v])swap(u,v);
    
    int diff = depth[u] - depth[v];
    
    for(int bit = 24; bit >= 0; bit--){
      if(diff&(1<<bit)){
        u = anc[u][bit];
      }
    }
    
    if(u ==v )return v;
    
    for(int bit = 24; bit >= 0; bit--){
      if(anc[u][bit] != anc[v][bit]){
        u = anc[u][bit];
        v = anc[v][bit];
      }
    }
    return anc[u][0];
  };
  
  
  //  --- for dynamic range query and update ----
  
  // essentially marking the entry and exit in the difference array inside fenwick tree
  vector<int> tin(n+1); 
  vector<int> tout(n+1);
  // maps the edge to the child node
  vector<int> edge_node(n,0);
  // notes the index of the nodes inside the difference array
  int timer= 1;
  // maps the value of the edge to the child
  vector<int> val(n+1,0);
  

  function<void(int,int)> dfs = [&](int nd, int par){
    tin[nd] = timer++;
    anc[nd][0] = par;
    for(int bit = 1; bit < 25; bit++){
      anc[nd][bit] = anc[anc[nd][bit-1]][bit-1];
    }
    for(auto& ar : adj[nd]){
      int ad = ar[0];
      int id = ar[1];
      int w  = ar[2];
      if(ad == par)continue;
      depth[ad] = depth[nd]  + 1;
      edge_node[id] = ad;
      val[ad] = w;
      dfs(ad, nd);
    }
    tout[nd] = timer++;
  };

  
  dfs(1, 0);
  fenwick tr(2*n+1);
  for(int i =2;i <= n; i++){
    tr.update(tin[i], val[i]);
    tr.update(tout[i], -val[i]);
  }
  int q; cin>>q;
  for(int i =0; i <q ; i++){
    int c; cin>>c;
    if(c== 1){ // update
      int idx, w; cin>>idx>>w;
      int nd = edge_node[idx];
      int delta = w - val[nd];
      tr.update(tin[nd], delta);
      tr.update(tout[nd], -delta);
      val[nd] = w; // update to new value
    }else{ // query
      int u,v; cin>>u>>v;
      int lc = lca(u,v);
      int pathsum = tr.query(tin[u]) + tr.query(tin[v]) - 2* tr.query(tin[lc]);
      cout << pathsum << endl;
    }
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