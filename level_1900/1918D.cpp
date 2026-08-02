/**
 *    author: Anicetus_7
 *    created: 2026-07-19 17:50:23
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
  for(int i =1; i<=n; i++)cin>>a[i];


  auto check = [&](int threshold){
    int cur_sum  = 0;
    set<pair<int,int>> window; // {dp[i], i}
    vector<int> dp(n+1,0); // dp[i] = min sum of blocked elems till i if i is blocked;
    dp[0] = 0;
    window.insert({dp[0],0});
    int l = 1;
    for(int i = 1; i <=n; i++){
      while(cur_sum > threshold){
        window.erase({dp[l-1],l-1});
        cur_sum -= a[l++];
      }

      auto [val,_]  = *window.begin();
      dp[i] = val + a[i];
      cur_sum += a[i];
      window.insert({dp[i], i});
    }
    cur_sum = 0;
    bool f = false;
    for(int i =n;i >=1; i--){
      if(cur_sum <=threshold && dp[i]<=threshold){
        f= true;
        break;
      }
      cur_sum += a[i];
    }
    return f;
  };
  
  int l =0, h = INF;
  while(l <= h){
    int mid = (l+h)>>1;
    if(check(mid)){
      h = mid-1;
    }else l = mid+1;
  }
  cout << l << endl;
  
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