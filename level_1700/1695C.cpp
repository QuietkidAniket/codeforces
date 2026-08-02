/**
 *    author: Anicetus_7
 *    created: 2026-04-26 22:06:33
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  int m,n; cin>>m>>n;
  vector<vector<int>> a(m, vector<int>(n));
  vector<vector<int>> dp_max(m, vector<int>(n));
  vector<vector<int>> dp_min(m, vector<int>(n));

  for(int i =0 ;i <m; i++){
    for(int j= 0; j < n; j++){
      cin>>a[i][j];
    }
  }

  dp_max[0][0] = dp_min[0][0] = a[0][0];
  
  for(int i =1 ;i <m; i++){
    dp_max[i][0] = dp_min[i][0] = dp_max[i-1][0] + a[i][0];
  }
  for(int j= 1; j < n; j++){
    dp_max[0][j] = dp_min[0][j] = dp_max[0][j-1] +  a[0][j];
  }

  for(int i =1;i <m; i++){
    for(int j= 1; j < n; j++){
      dp_max[i][j] = max(dp_max[i][j-1], dp_max[i-1][j]) + a[i][j];
      dp_min[i][j] = min(dp_min[i][j-1], dp_min[i-1][j]) + a[i][j];
    }
  }

  if(dp_min[m-1][n-1] > 0 || dp_max[m-1][n-1] < 0 || dp_min[m-1][n-1] %2){
    cout << "NO\n";
  }else cout << "YES\n";
  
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