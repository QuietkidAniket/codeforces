/**
 *    author: Anicetus_7
 *    created: 2026-07-21 21:36:04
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
  for(int i =1; i<=n; i++) cin>>a[i];
  vector<vector<int>> adj(n+1);
  for(int i =0 ; i < n-1; i++){
    int u,v; cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  vector<int> dominating_sum(n+1,0);
  vector<int> max_freq(n+1,0);
  vector<map<int,int>> cnt(n+1);
  vector<int> ans(n+1);

  function<void(int,int)> dfs=  [&](int nd, int par){
    cnt[nd][a[nd]] = 1;
    max_freq[nd] = 1;
    dominating_sum[nd] = a[nd];

    for(int ad:  adj[nd]){
      if(ad == par)continue;
      dfs(ad, nd);
      // swap the smaller at parent with the larger child
      if(cnt[nd].size() < cnt[ad].size()){
        swap(max_freq[nd], max_freq[ad]);
        swap(cnt[nd], cnt[ad]);
        swap(dominating_sum[nd], dominating_sum[ad]);
      }
      // merge the smaller to the larger
      for(auto& [col, f] : cnt[ad]){
        int ncnt = (cnt[nd][col] += f);
        if(ncnt > max_freq[nd]){
          max_freq[nd] = ncnt;
          dominating_sum[nd] = col;
        }else if(ncnt == max_freq[nd]){
          dominating_sum[nd] += col;
        }
      }
      cnt[ad].clear();
    }
    ans[nd] = dominating_sum[nd];
  };

  dfs(1,0);
  for(int i =1; i<=n ; i++){
    cout << ans[i] << " ";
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