/**
 *    author: Anicetus_7
 *    created: 2026-08-28 11:16:37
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
  int w,b; cin>>w>>b;
  vector<vector<double>> dp(w+1, vector<double>(b+1,-1.0));
  function<double(int,int)> f = [&](int w, int b){
    if(w <= 0)return 0.0;
    else if(b <= 0)return 1.0;
    
    if(dp[w][b] != -1.0)return dp[w][b];

    double ans = (double)w/(w+b);
    double t = (double) b / (w+b) *((double)(b-1)/(w+b-1));
    if(b-2>=0 && w-1>=0)ans +=  t* (double)w/(w+b-2) * f(w-1, b-2);
    if(b-3>=0)ans += t* (double)(b-2)/(w+b-2) * f(w, b-3);
    return dp[w][b] = ans;
  };
  cout << fixed<<setprecision(9);
  cout << f(w, b) << "\n";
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