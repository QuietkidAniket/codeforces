/**
 *    author: Anicetus_7
 *    created: 2026-06-30 21:19:08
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

void Solve(){
  int n;cin>>n;
  vector<int> a(n+1); 
  vector<bool> sq(n+1); // perfect square?
  for(int i = 1;i<=n ;i++){
    cin>>a[i];
    int rt = sqrt(a[i]);
    if(rt*rt == a[i])sq[i] = true;
  }

  vector<vector<int>> adj(n+1);

  for(int i =0 ; i <n-1; i++){
    int u,v ;cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  vector<int> sz(n+1,0);
  int ans =0 ;
  function<void(int,int)> dfs = [&](int nd, int par){
    sz[nd] = 1;
    vector<int> subtrees;
    for(int ad:  adj[nd]){
      if(ad == par)continue;
      dfs(ad, nd);
      sz[nd] += sz[ad];
      if(sq[nd])subtrees.push_back(sz[ad]);
    }
    if(sq[nd]){ 
      // w lies above nd
      int r2 = 0, r3 =0 , rem= 0;
      for(int x: subtrees)r2 += x*x, r3 += x*x*x, rem += x;
      r2 += (n-1- rem)*(n-1- rem);
      r3 += (n-1- rem)*(n-1- rem)*(n-1- rem);

      ans += ((n-1)*(n-1) - r2)/2;


      // w  == nd
      ans += ((n-1)*(n-1)*(n-1) - 3*(n-1)*r2 + 2*r3)/6;

    }
  };
  dfs(1,0);

  cout <<ans << endl;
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