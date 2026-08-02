/**
 *    author: Anicetus_7
 *    created: 2026-07-03 16:29:10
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
  int n,m,target; cin>>n>>m>> target;
  vector<vector<int>> a(n, vector<int>(m,0));

  for(int i =0 ;i <n; i++){
    for(int j =0 ; j<m; j++){
      cin>>a[i][j];
    }
  }

  vector<vector<map<int,int>>> cnt(n, vector<map<int,int>>(m));
  int k = (n +m-2)/2;
  
  function<void(int,int,int,int)> dfs = [&](int r, int c, int pathlen, int xorsum){
    if(pathlen == k){
      cnt[r][c][xorsum]++;
      return;
    }
    // go right
    if(c + 1 < m){
      dfs(r, c+1, pathlen+1, xorsum^a[r][c+1]);
    }
    
    // go down
    if(r + 1 < n){
      dfs(r+1, c, pathlen+1, xorsum^a[r+1][c]);
    }
  };
  int ans =0;
  function<void(int,int,int, int)> dfs_2 = [&](int r, int c, int pathlen, int xorsum){
    if(pathlen == n+m-2-k){
      ans+= cnt[r][c][target^xorsum^ a[r][c]];
      return;
    }
    // go left
    if(c - 1 >=0){
      dfs_2(r, c-1, pathlen+1, xorsum^a[r][c-1]);
    }
    
    // go up
    if(r - 1 >=0){
      dfs_2(r-1, c, pathlen+1, xorsum^a[r-1][c]);
    }
  };
  if(n==1 && m==1){
    if(a[0][0] == target)cout<< "1\n";
    else cout << "0\n";
    return;
  }
  dfs(0,0,0,a[0][0]);
  dfs_2(n-1,m-1,0,a[n-1][m-1]);
  cout << ans << endl;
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