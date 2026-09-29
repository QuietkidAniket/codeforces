/**
 *    author: Anicetus_7
 *    created: 2026-08-31 18:04:41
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

struct SegMin{
    int n;
    vector<int> seg, lazy;
    // [SWITCH] For MAX: change INF to -INF, min to max
    static constexpr int NEUTRAL = INF;

    SegMin(int _n) {
        n = _n;
        seg.assign(4 * n + 5, NEUTRAL);
        lazy.assign(4 * n + 5, 0);
    }

    void push(int l, int r, int pos) {
        if (lazy[pos] == 0) return;
        seg[pos] += lazy[pos];
        if (l != r) {
            lazy[pos * 2] += lazy[pos];
            lazy[pos * 2 + 1] += lazy[pos];
        }
        lazy[pos] = 0;
    }

    void build(const vector<int>& a, int l, int r, int pos) {
        if (l == r) {
            seg[pos] = a[l];
            return;
        }
        int mid = (l + r) / 2;
        build(a, l, mid, pos * 2);
        build(a, mid + 1, r, pos * 2 + 1);
        // [SWITCH] Change min to max here
        seg[pos] = min(seg[pos * 2], seg[pos * 2 + 1]);
    }

    void update(int ql, int qr, int qval, int l, int r, int pos) {
        push(l, r, pos);
        if (ql > r || qr < l) return;
        if (ql <= l && qr >= r) {
            // seg[pos] = max(seg[pos], qval);
            lazy[pos] += qval;
            push(l, r, pos);
            return;
        }
        int mid = (l + r) / 2;
        update(ql, qr, qval, l, mid, pos * 2);
        update(ql, qr, qval, mid + 1, r, pos * 2 + 1);
        // [SWITCH] Change min to max here
        seg[pos] = min(seg[pos * 2], seg[pos * 2 + 1]);
    }

    int query(int ql, int qr, int l, int r, int pos) {
        push(l, r, pos);
        if (ql > r || qr < l) return NEUTRAL;
        if (ql <= l && qr >= r) return seg[pos];
        int mid = (l + r) / 2;
        // [SWITCH] Change min to max here
        return min(query(ql, qr, l, mid, pos * 2), query(ql, qr, mid + 1, r, pos * 2 + 1));
    }
};

struct SegTree{
    int n;
    vector<int> seg;
    vector<int> lazy;

    SegTree(int _n) {
        n = _n;
        seg.assign(4 * n + 5, 0);
        lazy.assign(4 * n + 5, 0);
    }

    void push(int l, int r, int pos) {
        if (lazy[pos] == 0) return;
        seg[pos] += lazy[pos] * (r - l + 1);
        if (l != r) {
            lazy[pos * 2] += lazy[pos];
            lazy[pos * 2 + 1] += lazy[pos];
        }
        lazy[pos] = 0;
    }

    void build(const vector<int>& a, int l, int r, int pos) {
        if (l == r) {
            seg[pos] = a[l];
            return;
        }
        int mid = (l + r) / 2;
        build(a, l, mid, pos * 2);
        build(a, mid + 1, r, pos * 2 + 1);
        seg[pos] = seg[pos * 2] + seg[pos * 2 + 1];
    }

    void update(int ql, int qr, int qval, int l, int r, int pos) {
        push(l, r, pos);
        if (ql > r || qr < l) return;
        if (ql <= l && qr >= r) {
            lazy[pos] += qval;
            push(l, r, pos);
            return;
        }
        int mid = (l + r) / 2;
        update(ql, qr, qval, l,  mid, pos * 2);
        update(ql, qr, qval, mid + 1, r, pos * 2 + 1);
        seg[pos] = seg[pos * 2] + seg[pos * 2 + 1];
    }

    int query(int ql, int qr, int l, int r, int pos) {
        push(l, r, pos);
        if (ql > r || qr < l) return 0;
        if (ql <= l && qr >= r) return seg[pos];
        int mid = (l + r) / 2;
        return query(ql, qr, l, mid, pos * 2) + query(ql, qr, mid + 1, r, pos * 2 + 1);
    }
};

void Solve(){
  int n,q ; cin>>n>>q;
  vector<tuple<int,int,int>> edges(2*n-1);
  vector<vector<pair<int,int>>> adj(n+1);
  vector<int> rev(n+1,0);

  for(int i =1;i<= 2*n-2; i++){
    int u, v, w; cin>>u>>v>>w;
    edges[i] =  {u,v,w};
    if(v == 1){
      rev[u] = w;
    }else{
      adj[u].push_back({v,w});
      adj[v].push_back({u,w});
    }
  } 

  int timer = 0;
  vector<int> in(n+1,-1), out(n+1,-1);

  vector<int> path_val;
  path_val.push_back(0);
  int ptr = 1;
  vector<int> idx(n+1,0);

  vector<int> sz(n+1,0);
  vector<int> min_init(n+1,0);
  
  function<void(int,int,int)> dfs = [&](int nd, int par,int sum)->void{
    sz[nd] = 1;
    in[nd] = ++timer;
    path_val.push_back(sum);
    idx[nd] = ptr;
    min_init[ptr] = sum + rev[nd];
    ptr++;
    for(const auto& [ad, w]: adj[nd]){
      if(ad == par)continue;
      dfs(ad, nd, sum + w);
      sz[nd] += sz[ad];
    }
    out[nd] = ++timer;
  };
  
  dfs(1,0,0);
  
  SegTree tree(n);
  assert((int)path_val.size() == n+1);

  tree.build(path_val,1,n,1);

  SegMin minTree(n);
  minTree.build(min_init, 1, n,1);

  for(int i =0;i < q; i++){
    int c; cin>>c;
    if(c == 2){
      int u, v; cin>>u>>v;
      if(u == v){
        cout << "0\n";
        continue;
      }
      int distu  = tree.query(idx[u], idx[u], 1,n,1);
      int distv  = tree.query(idx[v], idx[v],1,n,1);
      int indirect = minTree.query(idx[u], idx[u]+ sz[u] -1,1 , n, 1);
      int res = indirect - distu + distv;

      if(in[u]<= in[v] && out[u] >= out[v]){
        res = min(res, distv - distu);
      }
      cout << res << "\n";

    }else{
      int index, val; cin>>index >> val;
      auto [u,v,w] = edges[index];
      int delta = val - w;
      edges[index] = {u,v,val};
      if(v== 1){
        minTree.update(idx[u],idx[u], delta,1,n,1 );
      }else{
        tree.update(idx[v],idx[v] + sz[v] -1, delta, 1,n, 1);
        minTree.update(idx[v], idx[v] + sz[v] -1, delta, 1,n, 1);
      }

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