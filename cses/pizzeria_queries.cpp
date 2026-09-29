/**
 *    author: Anicetus_7
 *    created: 2026-08-19 14:36:48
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

class segtree{
  int n;
  vector<int> seg;
  const int NEUTRAL = INF;
  int sign = 0;
  public:
  segtree(int n_,int sign_):  n(n_), sign(sign_) {
    seg.resize(4*n+ 5);
  }
  void build(vector<int>& a, int l, int r,int node){
    if(l == r){
      seg[node] = a[l] + (sign)* l;
      return;
    }
    int mid=  (l+r) >>1;
    build(a, l, mid, node*2);
    build(a, mid+1, r, node*2+1);
    seg[node] = min(seg[node*2], seg[node*2+1]);
  }
  void update(int idx, int val, int l, int r,  int node){
    if(l == r){
      seg[node] += val;
      return;
    }
    int mid = (l+r)>>1;
    if(idx <= mid){
      update(idx, val, l, mid, node*2);
    }else update(idx, val, mid+1, r, node*2+1);
    seg[node] = min(seg[node*2], seg[node*2+1]);
  }
  int query(int ql, int qr, int l, int r, int node){
    if(qr < l || ql > r)return NEUTRAL;
    if(ql <=l  &&  r<=qr){
      return seg[node];
    }
    int mid = (l+r) >>1;
    return min(query(ql, qr, l, mid, node*2), query(ql, qr, mid+1, r , node*2+1));
  }
};

void Solve(){
  int n,q; cin>>n>>q;
  vector<int> p(n+1);
  for(int i =1; i<=n ;i++){
    cin>>p[i];
  }
  segtree t1(n,-1);
  t1.build(p, 1, n, 1);
  segtree t2(n,1);
  t2.build(p, 1, n, 1);

  for(int i =0;i< q;i++){
    int c; cin>>c;
    if(c == 1){
      int idx, val; cin>>idx>>val;
      int delta=  val - p[idx];
      t1.update(idx, delta, 1, n, 1);
      t2.update(idx, delta, 1, n, 1);
      p[idx] = val;
    }else{
      int  idx; cin>>idx;
      int left = t1.query(1, idx, 1, n, 1) +  idx;
      int right = t2.query(idx, n, 1, n, 1) - idx;
      cout << min(left, right) << '\n';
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