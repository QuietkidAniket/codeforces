/**
 *    author: Anicetus_7
 *    created: 2026-08-29 22:32:21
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

struct Lazy{
  int start;
  int d;
};

struct segtree{
  vector<int> seg;
  vector<Lazy> lazy;
  int n;
  segtree(int n_): n(n_){
    seg.resize(4*n+5,0);
    lazy.resize(4*n+5, {0,0});
  };

  void build(vector<int>& a, int l, int r, int pos){
    if(l ==r){
      seg[pos] = a[l];
      return;
    }
    int mid = (l+r)>>1;
    build(a, l, mid, pos*2);
    build(a,mid+1,r, pos*2+1);
    seg[pos] = seg[pos*2] +  seg[pos*2+1];
  }
  void push(int l, int r,int pos){
    if(lazy[pos].d != 0){
      int len = r-l+1;
      // sn = n*(2*a0 + (n-1)*d)/2
      seg[pos] += len * (2* lazy[pos].start  +  (len-1)*lazy[pos].d)/2;
      if(l != r){
        lazy[2*pos].start += lazy[pos].start;
        lazy[2*pos].d += lazy[pos].d;
        int mid = (l+r)>>1;
        lazy[2*pos+1].start += lazy[pos].start + (mid- l+1)* lazy[pos].d;
        lazy[2*pos+1].d += lazy[pos].d;
      }
      lazy[pos].start = 0;
      lazy[pos].d= 0;
    }
  }
  void update(int ql, int qr, int l, int r, int pos){
    push(l,r, pos);
    if(qr<l || ql > r)return;
    if(ql <= l && r <= qr){
      lazy[pos].start += l-ql+1;
      lazy[pos].d +=1;
      push(l,r, pos);
      return;
    }
    int mid = (l+r)>>1;
    update(ql, qr, l, mid, 2*pos);
    update(ql, qr, mid+1, r, 2*pos+1);
    seg[pos] = seg[pos*2] + seg[pos*2+1];
  }
  
  int query(int ql, int qr, int l, int r, int pos){
    push(l,r,pos);
    if(qr<l || ql > r)return 0;
    if(ql <= l && r <= qr){
      return seg[pos];
    }
    int mid = (l+r)>>1;
    return query(ql, qr, l, mid, 2*pos) +query(ql, qr, mid+1, r, 2*pos+1);
  }
};


void Solve(){
  int n,q; cin>>n>>q;
  vector<int> a(n+1); 
  for(int i =0;i <n; i++){
    cin>>a[i+1];
  }

  segtree tree(n+1);
  tree.build(a, 1, n, 1);

  for(int i =0;i <q; i++){
    int c; cin>>c;
    int l, r; cin>> l>>r;
    if(c == 1){
      tree.update(l,r, 1, n, 1);
    }else{
      cout << tree.query(l,r, 1, n, 1) << "\n";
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