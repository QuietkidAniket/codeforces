/**
 *    author: Anicetus_7
 *    created: 2026-05-06 17:46:12
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
vector<vector<int>> divs(1e5+1);

void gen(){
  for(int i = 1; i<=1e5; i++){
    for(int j = i; j<=1e5; j+=i){
      divs[j].push_back(i);
    }
  }
}

void Solve(){
  int n,m; cin>>n>>m;
  vector<int> a(n);
  for(auto& x : a)cin>>x;

  
  map<int,int> mp;
  for(int i =0 ;i<n; i++){
    for(int x : divs[a[i]]){
      if(x > m)break;
      mp[x]++;
    }
  }
  
  // debug(mp);
  if(mp.size() < m){
    cout << "-1\n";
    return;
  }
  sort(a.begin(), a.end());
  int ans=INF;
  int l= 0, r= 0;
  int cnt = 0;
  mp.clear();
  while(r< n){
    // debug(l,r);
    for(int x: divs[a[r]]){
      if(x > m)break;
      if(++mp[x]==1)cnt++;
    }
    while(cnt == m){
      ans=  min(ans, a[r]- a[l]);
      for(int x: divs[a[l]]){
        if(x > m)break;
        mp[x]--;
        if(mp[x] == 0)cnt--;
      }
      l++;
    }
    r++;
  }

  cout << ans <<endl;
}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  cin>> t;
  gen();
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