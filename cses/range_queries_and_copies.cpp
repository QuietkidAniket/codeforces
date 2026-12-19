/**
 *    author: Anicetus_7
 *    created: 2026-12-19 13:22:19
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
  int val; 
  int32_t l, r;
} sgt[(int)5e6];

static int a[MAX];
static int32_t ptr = 0;

int32_t new_node(int val, int32_t l, int32_t r){
  sgt[++ptr] = {val, l, r};
  return ptr;
}

int32_t build(int l, int r){
  if(l == r)return new_node(a[l],0,0);
  int mid = (l+r)>>1;
  int32_t lc = build(l, mid);
  int32_t rc = build(mid+1, r);
  return new_node(sgt[lc].val +  sgt[rc].val, lc, rc);
}

int32_t update(int32_t prev, int l, int r, const int idx,const int val){
  if(l == r)return new_node(val,0,0);
  int mid = (l+r)>>1;
  if(idx <= mid){
    int32_t lc = update(sgt[prev].l, l, mid, idx, val);
    return new_node(sgt[lc].val + sgt[sgt[prev].r].val, lc, sgt[prev].r);
  }else{
    int32_t rc = update(sgt[prev].r, mid+1, r, idx, val);
    return new_node(sgt[sgt[prev].l].val + sgt[rc].val, sgt[prev].l, rc);
  }
}


int query(int32_t cur, int l, int r,const int ql,const int qr){
  if(qr < l || ql > r)return 0;
  if(ql <=l && r <= qr)return sgt[cur].val;
  int mid = (l+r) >>1;
  return query(sgt[cur].l, l, mid, ql, qr) +  query(sgt[cur].r, mid+1, r, ql,qr);
}



void Solve(){
  ptr =0;
  int n,q ;  cin>>n>>q;

  for(int i =1;i <= n; i++){
    cin>>a[i];
  }

  vector<int32_t> roots;
  roots.push_back(0);
  roots.push_back(build(1, n));

  for(int i =0 ;i< q;i++){
    int choice; cin>>choice;
    if(choice== 1){
      int k ;cin>>k;
      int idx; cin>>idx;
      int val; cin>>val;
      a[idx] = val;
      roots[k] = update(roots[k], 1, n, idx, val);
    }else if(choice  == 2){
      int k ;cin>>k;
      int l,r; cin>>l>>r;
      cout << query(roots[k], 1, n, l, r) << "\n";
    }else{
      int k; cin>>k;
      roots.push_back(roots[k]);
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