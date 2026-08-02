/**
 *    author: Anicetus_7
 *    created: 2026-04-28 16:15:11
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  int n; cin>>n;
  vector<vector<int>> adj(n+1);
  vector<int> deg(n+1,0);
  for(int i=0; i <n-1; i++){
    int u,v; cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
    deg[v]++;
    deg[u]++;
  }
  vector<int> vec;
  for(int i= 1; i<=n; i++)if(deg[i] >=3)vec.push_back(i);

  function<int(int,int)>  dfs= [&](int node, int par)->int{
    int cnt = 0, z= 0;
    for(int ad: adj[node]){
      if(par == ad)continue;
      int x = dfs(ad, node);
      cnt+= x;
      z += x==0;
    }
    return cnt + max(0ll, z-1);
  };

  if(n == 1)cout <<0 << endl;
  else if(vec.empty())cout << 1 << endl;
  else{
    int ans = INF;
    int x= vec.front();
    cout << dfs(x, 0) << endl;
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