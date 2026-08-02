/**
 *    author: Anicetus_7
 *    created: 2026-07-30 19:24:33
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

int n;
int seg[4*MAX];

void build(vector<int>& a, int l=1,int r = n, int node =1){
  if(l == r)seg[node] = a[l];
  else{
    int mid = (l+r)>>1;
    build(a, l, mid, 2*node);
    build(a, mid+1, r, 2*node+1);
    seg[node]= max(seg[2*node],seg[2*node+1] );
  }
}

void update_query(int val, int l=1, int r=n, int node = 1){
  if(l == r){
    seg[node] -= val;
    cout << l << " ";
  }else{
    int mid = (l+r)>>1;
    if(seg[2*node] >= val){
      update_query(val, l, mid, 2*node);
    }else{
      update_query(val, mid+1, r, 2*node+1);
    }
    seg[node] = max(seg[2*node], seg[2*node+1]);
  }
}

void Solve(){
  int m; cin>>n>>m;
  vector<int> a(n+1);
  for(int i =1; i<=n; i++){
    cin>>a[i];
  }
  build(a);

  for(int i= 0; i < m; i++){
    int val; cin>>val;
    if(seg[1] >=val){
      update_query(val);
    }else{
      cout << "0 ";
    }
  }
  cout << endl;

  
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