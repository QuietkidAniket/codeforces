/**
 *    author: Anicetus_7
 *    created: 2026-08-31 11:11:31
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
  int sum;
  int pref;
  Node operator+(const Node& other){
    Node t = {sum + other.sum, max(pref, sum +  other.pref)};
    return t;
  }
};

struct segtree{
  int n;
  vector<Node> seg;
  const Node NEUTRAL = {0,0};
  segtree(int n_) : n(n_)  {
    seg.resize(4*n + 5);
  }
  void build(vector<int>& a, int l, int r, int pos){
    if(l ==r){
      seg[pos] = {a[l], max(0ll, a[l])};
      return;
    }
    int mid = (l+r)>>1;
    build(a, l, mid, pos*2);
    build(a, mid+1, r, pos*2 + 1);
    seg[pos] = seg[pos*2] +  seg[pos*2+1];
  }
  void update(int idx, int val, int l, int r, int pos){
    if(l == r){
      seg[pos] = {val, max(0ll, val)};
      return;
    }
    int mid = (l+r)>>1;
    if(idx <= mid){
      update(idx, val, l, mid, pos*2);
    }else{
      update(idx, val, mid+1, r, pos*2+1);
    }
    seg[pos] = seg[pos*2] +  seg[pos*2+1];
  }

  Node query(int ql, int qr, int l, int r, int pos){
    if(ql > r || qr < l)return NEUTRAL;
    if(ql <= l && r <= qr){
      return seg[pos];
    }
    int mid =(l+r) >>1;
    return query(ql, qr, l, mid, pos*2) + query(ql, qr, mid +1, r, pos*2+1);
  }

};

void Solve(){
  int n,q; cin>>n>>q;
  vector<int> a(n+1);
  for(int i=1; i<=n ;i++)cin>>a[i];
  segtree tree(n);
  tree.build(a, 1,n, 1);
  for(int i =0; i< q; i++){
    int c; cin>>c;
    if(c == 1){
      int k, u; cin>>k>>u;
      tree.update(k, u, 1, n, 1);
    }else{
      int l,r ;cin>>l>>r;
      cout << tree.query(l,r, 1, n,1).pref <<"\n";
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