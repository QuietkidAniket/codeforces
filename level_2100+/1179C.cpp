/**
 *    author: Anicetus_7
 *    created: 2026-08-09 21:38:40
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
#define MAX (int)(1e6)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

/**
 * No pending lazy update on child version 
 */
class segtree{
  int n;
  vector<int> seg, lazy;
  public:
  segtree(int n_): n(n_){
    seg.resize(4*n+5,0);
    lazy.resize(4*n+5,0);
  }

  void push(int l, int r, int node){
    if(lazy[node] == 0)return;

    lazy[2*node] += lazy[node];
    seg[2*node] += lazy[node];
    lazy[2*node+1] += lazy[node];
    seg[2*node+1] +=lazy[node];
    lazy[node] = 0;
  }

  void update(int ql, int qr,int qval, int l=1, int r=MAX, int node=1){
    if(ql > r || l > qr )return;
    if(ql <=l && r <= qr){
      seg[node] += qval;
      lazy[node] += qval;
      return;
    }

    push(l,r,node);
    int mid=  (l+r)>>1;
    update(ql, qr, qval, l, mid, 2*node);
    update(ql, qr, qval, mid+1,r, 2*node+1);
    seg[node] = max(seg[2*node], seg[2*node+1]);
  }
  
  int query(int l=1, int r=MAX, int node=1){
    if(seg[node] <= 0)return -1ll;
    if(l == r)return l;
    
    push(l,r,node);
    int mid = (l+r)>>1;
    // No pending lazy update
    if(seg[node*2+ 1] > 0)return query(mid+1,r, node*2+1); 
    else return query(l, mid, node*2); 
  }
};

void Solve(){
  int n,m; cin>>n>>m;
  vector<int> a(n+1), b(m+1); 
  segtree tree(MAX+1);
  for(int i =1; i<=n ; i++){
    cin>>a[i];
    tree.update(1,a[i], 1);
  }
  for(int i =1; i<=m ; i++){
    cin>>b[i];
    tree.update(1, b[i], -1);
  }


  int q; cin>>q;
  for(int i =0; i <q; i++){
    int c;
    cin>>c;
    if(c == 1){ // change a[idx]
      int idx; cin>>idx;
      int val; cin>>val;
      tree.update(1, a[idx],-1);
      a[idx] = val;
      tree.update(1, a[idx], 1);
    }else{      // change b[idx]
      int idx; cin>>idx;
      int val; cin>>val;
      tree.update(1, b[idx], 1);
      b[idx] = val;
      tree.update(1, b[idx], -1);
    }
    cout << tree.query() << endl;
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
