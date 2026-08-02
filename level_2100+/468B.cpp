/**
 *    author: Anicetus_7
 *    created: 2026-07-22 20:28:28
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
#define MAX (int)(100010)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

int p[MAX], sz[MAX], par[MAX];

// A -> 100001, B -> 100002
const int A = 100001, B = 100002;
int find(int u){
  return par[u] = (u != par[u]? find(par[u]) : u);
}

void unite(int u, int v){
  int par_u = find(u);
  int par_v = find(v);
  if(par_u == par_v)return; 

  if(sz[par_u] < sz[par_v])swap(par_u,par_v);
  sz[par_u] += sz[par_v];
  par[par_v] = par_u;
}

void Solve(){
  int n,a ,b; cin>>n>>a>>b;
  map<int,int> idx; 

  for(int i =0 ; i <n; i++){
    cin>>p[i];
    idx[p[i]] = i;
  }
  fill(sz, sz+MAX, 1);
  iota(par, par+MAX, 0);

  for(int i =0;i <n; i++){
    if(idx.count(a-p[i])){
      unite(i, idx[a-p[i]]);
    }else{ 
      unite(i, B);
    }

    if(idx.count(b-p[i])){
      unite(i, idx[b-p[i]]);
    }else{
      unite(i, A);
    }
    
  }


  if(find(A) == find(B)){
    cout << "NO\n";
    return;
  }
  
  
  cout << "YES\n";
  for(int i =0 ; i <n; i++){
    cout<< (find(i)==find(A)? 0 : 1) <<" ";
  }
  cout << endl;

  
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