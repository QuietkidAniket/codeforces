/**
 *    author: Anicetus_7
 *    created: 2026-12-08 20:33:58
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
  int n, m; cin>>n>>m;

  vector<vector<int>> adj(n+1);
  vector<int> deg(n+1,0);

  for(int i =0;i <m; i++){
    int u, v; cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
    deg[u]++, deg[v]++;
  }   

  vector<int> cand;

  for(int i = 1; i <=n ;i++){
    if(deg[i] >= 4)cand.push_back(i);
  }
  vector<pair<int,int>> edges;
  vector<int> time(n+1,INF);
  int timer = 0;

  function<int(int,int)> dfs = [&](int node, int par) ->int{
    time[node] = timer++;
    for(int ad:  adj[node]){
      if(ad == par)continue;
      edges.push_back({node, ad});
      if(time[ad] < time[node]){
        set<int> st;
        for(auto& [u,v] : edges){
          st.insert(v);
        }
        int cn = ad;
        int cnt= 0;
        int d[2];
        for(int x : adj[cn]){
          if(cnt == 2)break;
          if(!st.count(x)){
            d[cnt] = x;
            cnt++;
            st.insert(x);
          }
        }
        if(cnt < 2){
          edges.pop_back();
          continue;
        }

        cout << "YES\n";
        cout << edges.size() + 2 << "\n";
        for(auto& [u,v] : edges){
          cout << u << " " << v <<"\n";
        }
        cout << cn << " " << d[0] <<"\n";
        cout << cn << " " << d[1] <<"\n";
        return 1;
      }
      int res = dfs(ad, node);
      if(res){
        return 1;
      }
      edges.pop_back();
    }
    time[node] = INF;
    return 0;
  };
  
  // debug(cand);
  for(int cn :  cand){
    timer = 0;
    time.assign(n+1, INF);
    int res = dfs(cn, 0);
    if(res){
      return; 
    }
  }
  cout << "NO\n";
  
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