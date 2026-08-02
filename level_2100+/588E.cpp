/**
 *    author: Anicetus_7
 *    created: 2026-07-20 23:25:57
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
  int n, m, q; 
  cin >> n >> m >> q;

  vector<vector<int>> adj(n + 1);

  for(int i = 0; i < n - 1; i++){
    int u, v; 
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  } 
  
  vector<vector<int>> city(n + 1);
  for(int i = 0; i < m; i++){
    int c; 
    cin >> c;
    if (city[c].size() < 10) {
        city[c].push_back(i + 1);
    }
  } 
  
  vector<vector<pair<int, vector<int>>>> lift(n + 1, vector<pair<int, vector<int>>>(18)); 
  vector<int> depth(n + 1, 0);

  auto append = [](vector<int>& dest, const vector<int>& src){
    int sz_dest = dest.size();
    int sz_src = src.size();
    vector<int> res;
    int i = 0, j = 0;
    
    while(i < sz_dest && j < sz_src){
      if(res.size() == 10) break;
      if(dest[i] < src[j]){
        res.push_back(dest[i++]);
      } else if (dest[i] > src[j]) {
        res.push_back(src[j++]);
      } else {
        // Fix: Properly handle equality to prevent duplicates
        res.push_back(dest[i]);
        i++; j++; 
      }
    }
    
    while(i < sz_dest && res.size() < 10){
      res.push_back(dest[i++]);
    }

    while(j < sz_src && res.size() < 10){
      res.push_back(src[j++]);
    }
    
    dest = res;
  };

  function<void(int,int)> dfs = [&](int node, int par){
    vector<int> base_state = city[node];
    
    append(base_state, city[par]);

    lift[node][0] = {par, base_state};
    
    for(int bit = 1; bit < 18; bit++){
      int anc = lift[node][bit - 1].first;
      
      // Merge the current half with the ancestor's half
      vector<int> merged = lift[node][bit - 1].second;
      append(merged, lift[anc][bit - 1].second);
      
      lift[node][bit] = {lift[anc][bit - 1].first, merged};
    }
    
    for(int ad : adj[node]){
      if(ad == par) continue;
      depth[ad] = depth[node] + 1;
      dfs(ad, node);
    }
  };

  auto find = [&](int u, int v){
    if(u == v) return city[u];
    if(depth[u] > depth[v]) swap(u, v);

    int diff = depth[v] - depth[u];

    vector<int> s;
    append(s, city[u]);
    append(s, city[v]);
    
    // Adjusted loops for 18 bits
    for(int i = 17; i >= 0; i--){
      if(diff & (1 << i)){
        append(s, lift[v][i].second);
        v = lift[v][i].first;
      }
    } 
    
    if(u == v) return s;

    for(int bit = 17; bit >= 0; bit--){
      if((1 << bit) <= depth[u] && lift[u][bit].first != lift[v][bit].first){
        append(s, lift[u][bit].second);
        append(s, lift[v][bit].second);
        u = lift[u][bit].first;
        v = lift[v][bit].first;
      }
    }
    
    append(s, lift[u][0].second);
    append(s, lift[v][0].second);
    return s;
  };
  
  dfs(1, 0);

  for(int i = 0; i < q; i++){
    int v, u, a; 
    cin >> v >> u >> a;
    auto res = find(v, u);
    
    int cnt = min(a, (int)res.size());
    cout << cnt << " ";
    for(int j = 0; j < cnt; j++){
      cout << res[j] << " ";
    }
    cout << "\n"; 
  }
}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  // cin >> t;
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