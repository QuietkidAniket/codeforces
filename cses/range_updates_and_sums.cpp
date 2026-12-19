/**
 *    author: Anicetus_7
 *    created: 2026-12-17 14:27:53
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

int seg[4*MAX+5];
int inc[4*MAX + 5];
bool stdone[4*MAX+5];
int stvl[4*MAX +  5];

int a[MAX+1];

// 1 -> range addition, 2-> range set

void build(int l, int r, int pos){
  if(l == r){
    seg[pos] = a[l];
    return;
  }
  int mid = (l+r)>>1;
  build(l, mid, pos*2);
  build(mid+1,r, pos*2+1);
  seg[pos] = seg[pos*2] + seg[pos*2+1];
}

void push(int l, int r, int pos){
  if(stdone[pos]){
    seg[pos] = (r-l+1) * stvl[pos];

    if(l != r){
      stvl[2*pos] = stvl[pos];
      stdone[2*pos] = true;
      inc[2*pos] = 0;
      
      stvl[2*pos+1] = stvl[pos];
      stdone[2*pos+1] = true;
      inc[2*pos+1] = 0;
    }

    stvl[pos] = 0;
    stdone[pos] = false;
  }
  if(inc[pos]){
    seg[pos] += (r-l+1)* inc[pos];
    if(l != r){
      inc[2*pos] += inc[pos];
      inc[2*pos+1] += inc[pos];
    }
    inc[pos] = 0;
  }
}

void update(int ql, int qr, int qval,int type, int l, int r, int pos){
  push(l,r , pos);
  if(r < ql || l > qr){
    return;
  }
  if(ql <=l && r <= qr){
    if(type==1){
      inc[pos] += qval;
      push(l, r, pos);  
      return;
    }else{
      stvl[pos] = qval;
      stdone[pos] = true;
      push(l, r, pos);
      return;
    }
  }
  int mid = (l+r)>>1;
  update(ql, qr, qval, type, l, mid, pos*2);
  update(ql, qr, qval, type, mid+1,r,  pos*2+1);
  seg[pos] = seg[pos*2] + seg[pos*2+1];
}

int query(int ql, int qr, int l, int r, int pos){
  push(l, r, pos);
  if(r < ql || l > qr){
    return 0;
  }
  if(ql <=l && r <= qr){
    return seg[pos];
  }
  int mid = (l+r)>>1;
  return query(ql, qr, l, mid, pos*2) + query(ql, qr, mid+1, r, pos*2+1);
}

void Solve(){
  int n,q; cin>>n>>q;
  for(int i =1; i<=n; i++)cin>>a[i];

  build(1,n,1);

  for(int i =0 ;i <q; i++){
    int c; cin>>c;
    int l,r; cin>>l>>r;

    if(c == 1){
      int x; cin>>x;
      update(l,r,x,  1, 1, n, 1);
    }else if(c== 2){
      int x; cin>>x;
      update(l,r,x,  2, 1, n, 1);
    }else{
      cout << query(l,r, 1,n,1) << "\n";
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
