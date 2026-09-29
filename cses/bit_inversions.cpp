/**
 *    author: Anicetus_7
 *    created: 2026-08-19 16:15:23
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

class Node{
  public:
  int lz, rz, lo, ro, mx, totz, toto;
  Node(){}
  Node(int a) : lz(a), rz(a), lo(a), ro(a), mx(a), totz(a), toto(a) {}
  Node(int a,int b, int c, int d, int e, int f, int g) : lz(a), rz(b), lo(c), ro(d), mx(e), totz(f), toto(g) {}
  Node operator+(Node& other){
    int nlz = max(lz, (toto == 0? totz + other.lz : 0));
    int nrz = max(other.rz, (other.toto == 0? other.totz + rz : 0));
    int nlo = max(lo, (totz == 0? toto + other.lo : 0));
    int nro = max(other.ro, (other.totz == 0? other.toto + ro : 0));
    int nmx = max({rz + other.lz, ro + other.lo, other.mx , mx}); 
    int ntotz = other.totz + totz;
    int ntoto = other.toto + toto;
    Node temp(nlz, nrz, nlo, nro, nmx, ntotz, ntoto);
    return temp;
  }
};


class segtree{
  public:
  int n;
  vector<Node> seg;
  segtree(int n_):  n(n_) {
    seg.resize(4*n+ 5);
  }
  void build(vector<int>& a, int l, int r,int node){
    if(l == r){
      Node temp(a[l]);
      temp.lz ^= 1;
      temp.rz ^= 1; 
      temp.mx = 1;
      temp.totz ^= 1;
      seg[node] = temp;
      return;
    }
    int mid=  (l+r) >>1;
    build(a, l, mid, node*2);
    build(a, mid+1, r, node*2+1);
    seg[node] = seg[node*2] + seg[node*2+1];
  }

  void update(int idx, int l, int r,  int node){
    if(l == r){
      seg[node].lz ^= 1;
      seg[node].rz ^= 1;
      seg[node].lo ^= 1;
      seg[node].ro ^= 1;
      seg[node].toto ^= 1;
      seg[node].totz ^= 1;
      return;
    }
    int mid = (l+r)>>1;
    if(idx <= mid){
      update(idx, l, mid, node*2);
    }else update(idx, mid+1, r, node*2+1);
    seg[node] = seg[node*2] + seg[node*2+1];
  }
  // int query(int ql, int qr, int l, int r, int node){
  //   if(qr < l || ql > r)return NEUTRAL;
  //   if(ql <=l  &&  r<=qr){
  //     return seg[node];
  //   }
  //   int mid = (l+r) >>1;
  //   return query(ql, qr, l, mid, node*2) + query(ql, qr, mid+1, r , node*2+1);
  // }
};


void Solve(){
  string s; cin>>s;
  int n= s.size();
  vector<int> a(n+1);
  segtree tree(n);  
  for(int i =1; i <=n ;i++){
    a[i] = s[i-1]-'0';
  }
  tree.build(a,1 ,n,1);

  int m;cin>>m;
  for(int  i= 0; i <m; i++){
    int idx; cin>>idx;
    tree.update(idx, 1,n,1);
    a[idx] ^= 1;
    cout << tree.seg[1].mx << ' '; 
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