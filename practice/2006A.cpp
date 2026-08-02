/**
 *    author: Anicetus_7
 *    created: 2026-03-23 10:01:27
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
  vector<int> adj[n+1];

  for(int i =0 ;i<n-1;i++){
    int u,v; cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  string s ; cin>>s;
  vector<int> cnt(4,0);
  function<void(int,int)> f = [&](int node, int par)->void{
    bool leaf=true;
    for(int an : adj[node]){
      if(an == par)continue;
      leaf = false;
      f(an, node);
    }
    if(leaf){
      if(s[node-1] == '?')cnt[2]++;
      else cnt[s[node-1]-'0']++;
      return;
    }else if(s[node-1] == '?' && node!= 1)cnt[3]++;
  };
  f(1,0);
  // check the root
  if(s[0] == '?'){
    if(cnt[0] > cnt[1])cout << cnt[0] + cnt[2]/2 << endl;
    else if(cnt[0] < cnt[1])cout << cnt[1] + cnt[2]/2 <<endl;
    else{
        cout << (cnt[2]+ (cnt[3]%2) )/2 + cnt[1] << endl;
    } 
  }else if(s[0] == '1'){
    cout << cnt[0] + (cnt[2]+1)/2 <<endl;
  }else cout << cnt[1] + (cnt[2]+1)/2 <<endl;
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