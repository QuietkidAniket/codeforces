/**
 *    author: Anicetus_7
 *    created: 2026-04-23 20:52:54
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
  int q; cin>>q;
  vector<int> a(n+1);
  for(int i=1; i<=n; i++)cin>>a[i];

  vector<int> timer(n+1,1);
  vector<int> cycle(n+1,0);
  vector<int> vis(n+1,0);

  vector<vector<int>> par(n+1, vector<int>(18, 0));

  function<int(int)> dfs = [&](int node)->int{ // returns 1 if cycle, otherwise 0
    vis[node] = 1;
    int ad = a[node];
    if(node == ad){
      cycle[node] = node;
      return 0;
    }

    if(timer[ad] !=1 && timer[ad] < timer[node]){
      cycle[node] = node;
      return node;
    }

    for(int bit =1;bit<18; bit++){
      par[node][bit] = par[par[node][bit-1]][bit-1];
    }
    par[ad][0] = node;
    timer[ad] = timer[node] +1;
    cycle[node] = dfs(ad);
    return cycle[node];
  };

  for(int i=1;i <=n; i++){
    if(!vis[i]){
      par[i][0] = i;
      dfs(i);
    }
  }

  auto find = [&](int u, int v)->int{
    int tu = u, tv = v;
    while(timer[u] !=  timer[v]){
      u = par[u][0];
      v = par[v][0];
    }
    if(u == v)return 0;
    int l = 0, h= 17; 
    while(l <=h ){
      int mid= (l+h)>>1;
      if(par[u][mid] == par[v][mid]){
        l = mid + 1;
      }else{
        h = mid-1;
      }
    }
    return timer[u]+ timer[v] - 2*timer[par[u][h]];
  };


  for(int i=0;i <q; i++){
    int u,v; cin>>u>>v;
    if(cycle[u] == cycle[v]){
      if(cycle[u]){
        if(timer[u] < timer[v]){
          cout << timer[v] - timer[u] << endl;
        }else{
          cout << timer[cycle[u]]- timer[u] + timer[v] <<endl;
        }
      }else{
        cout << find(u,v) << endl;
      }
    }else{
      cout << -1 << endl;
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