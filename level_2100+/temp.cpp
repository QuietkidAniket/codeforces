/**
 *    author: Anicetus_7
 *    created: 2026-07-25 15:10:42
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

struct SegTree{ // minimum
  int n; 
  vector<int> seg, lazy;
  static constexpr int NEUTRAL = INF;
  SegTree(int _n){
    n = _n;
    seg.assign(4*n+5, NEUTRAL);
    lazy.assign(4*n+5, 0);
  }
  void push(int l, int r, int pos){
    if(lazy[pos] == 0)return;
    seg[pos] += lazy[pos];
    if(l != r){
      lazy[pos*2] += lazy[pos];
      lazy[pos*2+1] += lazy[pos];
    }
    lazy[pos] = 0;
  }
  void build(vector<int>& a, int l, int r, int pos){
    if(l == r){
      seg[pos] = a[l];
      return;
    }
    int mid =  (l+r)>>1;
    build(a,l, mid, pos*2);
    build(a,mid+1, r, pos*2+1);
    seg[pos] = min(seg[pos*2], seg[pos*2+1]);
  }
  
  int query(int l, int r, int pos, int ql, int qr){
    push(l,r, pos);
    if(l > qr || r < ql)return NEUTRAL;
    if(l <= ql || r >= qr)return seg[pos];
    int mid =  (l+r)>>1;
    
    return min(query(l, mid, pos*2, ql, qr),  query(mid+1, r, pos*2+1, ql, qr));
  }
  
  void update(int l, int r, int pos, int ql, int qr, int qval){
    push(l,r, pos);
    if(l > qr || r < ql)return;
    if(l <= ql || r >= qr){
      lazy[pos] += qval;
      push(l,r, pos);
      return;
    }
    int mid = (l+r)>>1;
    update(l, mid, pos*2, ql, qr, qval);
    update(mid+1, r, pos*2+1, ql, qr, qval);
    seg[pos] = min(seg[pos*2], seg[pos*2+1]);
  }
  
};

void Solve(){
  vector<int> a = {0, 10,2,3,4,5,6,10};
  int n= a.size();
  SegTree sgt(n);
  sgt.build(a, 1,n, 1);
  cout << sgt.query(1,n,1,1,n) << endl; 
  sgt.update(1,n,1,2,4,10);
  cout << sgt.query(1,n,1,1,n) << endl; 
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