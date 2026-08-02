/**
 *    author: Anicetus_7
 *    created: 2026-07-15 08:46:28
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
  int n,m;cin>>n>>m;
  vector<int> cnt(n+2,0);
  vector<vector<int>> start(n+2);
  for(int i= 0 ; i < m; i++){
    int l,r; cin>>l>>r;
    cnt[l]++, cnt[r+1]--;
    start[l].push_back(r);
  }

  for(int i= 1;i <=n; i++){
    cnt[i] += cnt[i-1];
  }
  priority_queue<int> pq;
  vector<int> mx_r(n+2,0);
  for(int i =1; i <=n; i++){
    for(int r: start[i])pq.push(r);
    while(!pq.empty() && pq.top() < i){
      pq.pop();
    }
    if(!pq.empty())mx_r[i] = pq.top();
    else mx_r[i] = i;
  }

  vector<int> dp(n+2, 0);

  for(int i= n; i>=1; i--){
    dp[i] = max(dp[i+1], dp[mx_r[i]+1] + cnt[i]);
  }
  cout << dp[1] << endl;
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