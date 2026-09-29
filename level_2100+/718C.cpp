/**
 *    author: Anicetus_7
 *    created: 2026-09-01 17:34:01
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

struct segtree{
  int n;
  vector<matrix> lazy;
  vector<matrix> seg;
  segtree(int n_) : n(n_) {
    lazy.resize(4*n+ 5, matrix(1,0,0,1));
    seg.resize(4*n+ 5);
  }
  void build(vector<int>& a, int l, int r,int pos){
    if(l ==r){
      seg[pos] = transition_matrix.pow(a[l]-1)  * initial_matrix;
      return;
    }
    int mid = (l+r)>>1;
    build(a, l, mid, pos*2);
    build(a, mid+1, r, pos*2+1);
    seg[pos] = seg[pos*2] + seg[pos*2 + 1];
  }
  void push(int l, int r,int pos){
    if(!lazy[pos].isIdentity()){
      seg[pos] = lazy[pos] * seg[pos];
      if(l != r){
        lazy[pos*2] =  lazy[pos*2] * lazy[pos];
        lazy[pos*2 + 1] =  lazy[pos*2+ 1] * lazy[pos];
      }
      lazy[pos] = matrix(1,0,0,1);
    }
  }
  void update(int ql, int qr, const matrix& val, int l, int r, int pos){
    push(l, r, pos);
    if(ql > r || qr < l)return;
    if(ql <= l && r <= qr){
      lazy[pos] = lazy[pos] * val;
      push(l,r,pos);
      return;
    }
    int mid = (l+r)>>1;
    update(ql, qr, val, l, mid, pos*2);
    update(ql, qr, val, mid+1, r, pos*2 + 1);
    seg[pos] = seg[pos*2] + seg[pos*2+ 1];
  }
  matrix query(int ql, int qr, int l, int r,int pos){
    push(l,r, pos);
    if(ql > r || qr < l)return matrix();
    if(ql <= l && r <= qr){
      return seg[pos];
    }
    int mid = (l+r)>>1;
    return query(ql,qr, l, mid, pos*2) + query(ql, qr, mid+1, r,pos*2+1);
  }
};


void Solve(){
  int n,q; cin>>n>>q;
  vector<int> a(n+1);
  for(int i =1;i<= n; i++){
    cin>>a[i];
  }

  segtree sgt(n);
  sgt.build(a, 1, n, 1);

  for(int i =0 ; i <q; i++){
    int c; cin>>c; 
    if(c == 1){
      int l, r, x; cin>>l>>r>>x;
      matrix T_x  = transition_matrix.pow(x);
      sgt.update(l, r, T_x, 1, n, 1);
    }else{
      int l, r; cin>>l>>r;
      cout << sgt.query(l, r, 1, n, 1).mat[0][0] << "\n";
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