/**
 *    author: Anicetus_7
 *    created: 2026-08-16 22:48:55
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

struct Node{
  int l, r, mx, tot;
};

class segtree{
  public:
  int n;
  vector<Node> seg;
  segtree(int n_) : n(n_) {
    seg.resize(4*n +5);
  }

  void seg_update(int pos){
    seg[pos].mx = max({seg[2*pos].mx, seg[pos*2 + 1].mx, seg[pos*2].r +  seg[pos*2+1].l });
    seg[pos].l = max(seg[2*pos].l, seg[2*pos].tot +  seg[2*pos+1].l);
    seg[pos].r = max(seg[2*pos+1].r, seg[2*pos+1].tot +  seg[2*pos].r);
    seg[pos].tot = seg[pos*2].tot + seg[pos*2+1].tot;
  }

  void build(vector<int>& a, int l,int r,int pos=1){
    if(l == r){
      int res = max(a[l], 0ll);
      Node obj = {res, res, res, a[l]};
      seg[pos] = obj;
      return;
    }
    int mid = (l+r)>>1;
    build(a, l, mid, pos*2);
    build(a, mid+1, r, pos*2 +1);
    seg_update(pos);
  }

  void update(int idx, int qval, int l, int r, int pos){
    if(l == r){
      seg[pos].l = max(0ll, qval);
      seg[pos].r = max(0ll, qval);
      seg[pos].mx = max(0ll, qval);
      seg[pos].tot = qval;
      return;
    }
    int mid = (l+r)>>1;
    if(idx <= mid){
      update(idx, qval, l, mid, pos*2);
    }else update(idx, qval, mid+1, r, pos*2+1);
    seg_update(pos);
  }
};


void Solve(){
  int n,m;cin>>n>>m;
  vector<int> a(n+1);

  for(int i =1; i<=n; i++)cin>>a[i];

  segtree tree(n+1);
  tree.build(a, 1, n, 1);

  for(int i =0 ;i < m; i++){
    int idx, val; cin>>idx>>val;
    tree.update(idx, val, 1, n, 1);
    cout << tree.seg[1].mx << '\n';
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