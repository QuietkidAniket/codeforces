/**
 *    author: Anicetus_7
 *    created: 2026-08-20 16:32:55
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
  int cnt1, cnt0;
  Node operator+(const Node& other){
    Node t;
    int c = min(cnt0, other.cnt1);
    t.cnt0 = cnt0 + other.cnt0 - c;
    t.cnt1 = cnt1 + other.cnt1 - c;
    return t;
  }
};

struct segtree{
  int n;
  vector<Node> seg;
  segtree(int n_) : n(n_){
    seg.resize(4*n+5);
  }
  void build(vector<int>& a, int l, int r, int pos){
    if(l == r){
      Node t;
      t.cnt1 = a[l];
      t.cnt0 = a[l] ^1;
      seg[pos]= t;
      return;
    };
    int mid = (l+r) >>1;
    build(a, l , mid, pos*2);
    build(a, mid+1, r, pos*2+1);
    seg[pos] = seg[pos*2] + seg[pos*2+1];
  }

  void update(int idx, int l, int r, int pos){
    if(l == r){
      seg[pos].cnt0 ^= 1;
      seg[pos].cnt1 ^= 1;
      return;
    }
    int mid = (l+r)>>1;
    if(idx<= mid){
      update(idx, l, mid, pos*2);
    }else update(idx, mid+1, r, pos*2+1);
    seg[pos] = seg[pos*2] + seg[pos*2+1];
  }
  Node query(int ql, int qr, int l, int r, int pos){
    if(qr< l || ql >r)return Node(0,0);
    if(ql <= l && r <= qr){
      return seg[pos];
    }
    int mid= (l+r)>>1;
    return query(ql, qr, l, mid, pos*2) + query(ql, qr, mid+1,r,  pos*2+1);
  }
};

void Solve(){
  string s; cin>>s;
  int n = s.size();
  vector<int> a(n+1);
  for(int i =1;i <=n ;i++){
    a[i] = s[i-1] - '0';
  }
  segtree tree(n);
  tree.build(a, 1, n, 1);

  int q; cin>>q;
  for(int i =0; i < q; i++){
    int k; cin>>k;
    if(k == 1){
      int idx; cin>>idx;
      tree.update(idx, 1, n, 1);
    }else{
      int l, r; cin>>l>>r;
      auto ans = tree.query(l,r, 1,n, 1);
      cout << ans.cnt0 + ans.cnt1 <<"\n";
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