/**
 *    author: Anicetus_7
 *    created: 2026-09-29 09:21:30
**/
#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
#ifndef ONLINE_JUDGE
#include <bits/debug.h>
#else
#define DEBUG(x) 42 
#endif
using namespace std;
// #define int long long
#define INF (int)1e9
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());


int z[MAX];
vector<int> adj[MAX];
int sz[MAX];
int heavy[MAX];
int depth[MAX];
int chain_head[MAX];
int pos[MAX];
int tree_val[MAX];
int timer =0;
int parent[MAX];

const int NEUTRAL = -INF;
int seg[4*MAX];
int n;

void build(int l, int r, int pos) {
  if (l == r) {
      seg[pos] = tree_val[l];
      return;
    }
  int mid = (l + r) / 2;
  build(l, mid, pos * 2);
  build(mid + 1, r, pos * 2 + 1);
  seg[pos] = max(seg[pos * 2], seg[pos * 2 + 1]);
}

void update(int l, int r, int pos, int idx, int qval) {
  if (l == r) {
    seg[pos] += qval;
    return;
  }
  int mid = (l + r) / 2;
  if(idx <= mid){
    update(l, mid, pos * 2, idx, qval);
  }else{
    update(mid + 1, r, pos * 2 + 1, idx, qval);
  }
  seg[pos] = max(seg[pos * 2], seg[pos * 2 + 1]);
}

int query(int l, int r, int pos, int ql, int qr) {
  if (ql > r || qr < l) return NEUTRAL;
  if (ql <= l && qr >= r) return seg[pos];
  int mid = (l + r) / 2;
  return max(query(l, mid, pos * 2, ql, qr), query(mid + 1, r, pos * 2 + 1, ql, qr));

}

void dfs(int node, int par){
  sz[node] = 1;
  parent[node] = par;
  chain_head[node] = node;
  int mx = 0, mxid = -1;
  for(int ad : adj[node]){
    if(ad == par)continue;
    depth[ad]  = depth[node] + 1;
    dfs(ad, node);
    sz[node] += sz[ad]; 
    if(mx < sz[ad]){
      mxid = ad;
      mx = sz[ad];
    }
  }
  heavy[node] = mxid;
}

void dfs_head(int node, int par){
  pos[node] = timer;
  tree_val[timer++] = z[node];

  if(heavy[node] != -1){
    chain_head[heavy[node]] = chain_head[node];
    dfs_head(heavy[node], node);
  }

  for(int ad : adj[node]){
    if(ad ==par || heavy[node] == ad )continue;
    dfs_head(ad, node);
  }
}

void Solve(){
  int q;cin>>n>>q;
  for(int i =1; i<= n; i++){
    cin>>z[i];
  }

  for(int i =0 ;i <n-1; i++){
    int u,h; cin >>u>>h;
    adj[u].push_back(h);
    adj[h].push_back(u);
  }
  timer = 1;

  dfs(1,0);
  dfs_head(1, 0);

  build(1,n,1);

  auto query_hld = [&](int u, int v){
    int res = -INF;
    // if on different chains, then jump the node with deeper chain head
    while(chain_head[u] != chain_head[v]){
      if(depth[chain_head[u]] < depth[chain_head[v]]){
        swap(u,v);
      }
      res = max(res, query(1,n,1,pos[chain_head[u]], pos[u]));
      u = parent[chain_head[u]];
    }
    if(depth[u] < depth[v]){
      swap(u,v);
    }
    res = max(res, query(1,n,1,pos[v], pos[u]));
    return res;
  };

  for(int i =0 ;i< q; i++){
    int c; cin>>c;
    if(c== 1){
      int s,x; cin>>s>>x;
      update(1,n, 1,pos[s], x- z[s]);
      z[s] = x;
    }else{
      int a, b; cin>>a>>b;
      cout<< query_hld(a, b) <<"\n";
    }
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