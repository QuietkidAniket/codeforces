/**
 *    author: Anicetus_7
 *    created: 2026-09-03 09:18:09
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

struct matrix{
  int mat[2][2];

  matrix(int a = 0, int b=0, int c=0, int d=0){
    mat[0][0] = a;
    mat[0][1] = b;
    mat[1][0] = c;
    mat[1][1] = d;
  }
  matrix operator+(const matrix& other) const{
    matrix res;
    for(int i =0 ;i <2; i++){
      for(int j =0; j <2; j++){
        res.mat[i][j] = mat[i][j] +  other.mat[i][j] ;
        if(res.mat[i][j]>= MOD) res.mat[i][j] -= MOD;
      }
    }
    return res;
  }
  
  matrix operator*(const matrix& other) const{
    matrix res;
    for(int i =0 ;i < 2; i++){
      for(int j =0; j< 2; j++){
        res.mat[i][j] =  mat[i][0] * other.mat[0][j] +  mat[i][1]*other.mat[1][j];
        res.mat[i][j] %= MOD;
      }
    }
    return res;
  }
  matrix pow(int exp) const{
    matrix res(1,0,0,1);
    matrix base = *this;
    while(exp > 0){
      if(exp&1)res = res * base;
      base = base * base;
      exp >>=1;
    }
    return res;
  }

  bool isIdentity(){
    return mat[0][0] == 1 && !mat[0][1]  && !mat[1][0] && mat[1][1] == 1;
  }
};

const matrix transition_matrix(1,1,1,0);
const matrix initial_matrix(1, 0,0,0);


auto get_fn(int n){
  return (transition_matrix.pow(n) * initial_matrix).mat[0][0];
}

auto get_sum(int n){
  return get_fn(n+2) - 1;
}

auto get_sum_range(int l, int r){
  return get_sum(r)- get_sum(l-1);
}

struct segtree{
  vector<int> seg;
  vector<pair<int,int>> lazy;
  int n;
  segtree(int n_):  n(n_) {
    seg.resize(4*n+5,0);
    lazy.resize(4*n+5, 0);
  }
  void build(vector<int>& a, int l, int r,int pos){
    if(l == r){
      seg[pos] = a[l];
      return;
    }
    int mid = (l+r)>>1;
    build(a, l, mid, pos*2);
    build(a, mid+1,r, pos*2+1);
    seg[pos] = seg[pos*2] + seg[pos*2 + 1];
  }
  void push(int l, int r,int pos){
    if(lazy[pos] != 0){
      int left = lazy[pos].a ;
      int get_sum_range(left, left + len);
      seg[pos] += lazy[pos];
      if(l !=r){
        lazy[pos*2] += lazy[pos];
        lazy[pos*2+1] += lazy[pos];
      }
      lazy[pos] = 0;
    }
  }
  void update(int ql, int qr, int l, int r, int pos){
    push(l, r, pos);
    if(ql > r|| l > qr)return;
    if(ql <= l && r <= qr){
      int left_n = (l-ql+ 1);
      int len = (r-l+1);
      lazy[pos] += 
      push(l,r, pos);
      return;
    }
    int mid = (l+r) >>1;
    update(ql, qr, l, mid, pos*2);
    update(ql, qr, mid+1, r, pos*2+1);
    seg[pos] = seg[pos*2] + seg[pos*2+1];
  }
  int query(int ql,int qr, int l,int r, int pos){
    push(l,r , pos);
    if(ql >r|| l > qr)return 0;
    if(ql <= l && r <= qr){
      return seg[pos];
    }
    int mid = (l+r) >>1;
    return query(ql,qr,l, mid, pos*2 ) +  query(ql, qr, mid+1, r, pos*2+1);
  }
};


void Solve(){
  int n, m; cin>>n>>m;
  vector<int> a(n+1);
  for(int i=1; i<=n; i++){
    cin>>a[i];
  }
  segtree tree(n);
  tree.build(a, 1,n,1);
  for(int i =0 ;i < m; i++){
    int c; cin>>c;
    int l,r; cin>>l>>r;
    if(c == 1){
      tree.update(l,r,1,n,1);
    }else{
      cout << tree.query(l,r,1,n,1) << "\n";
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