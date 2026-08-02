/**
 *    author: Anicetus_7
 *    created: 2026-03-24 17:52:30
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  string s;  cin>>s;
  int n= s.size();
  vector<vector<int>> dp(n+1, vector<int> (n,0));
  int mx =0;
  for(int len =1;len < n; len++){
    for(int i =0; i <n-len; i++){
      dp[len][i]= (s[i]==s[i+len] || s[i+len]=='?' || s[i]=='?')? 1:0;
    }
    int cur =0;
    for(int i = 0 ;i <n; i++){
      if(dp[len][i])cur++;
      else if(!dp[len][i])cur=0;
      if(cur == len)mx= max(cur, 2*len);
    }
    if(cur == len)mx= max(cur, 2*len);
  }
  cout << mx << endl;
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