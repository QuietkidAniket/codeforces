/**
 *    author: Anicetus_7
 *    created: 2026-07-29 20:27:37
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
  int n; cin>>n;
  vector<int> a(n); 
  int sum = 0;
  set<pair<int,int>> st;

  for(int i =0 ; i< n; i++){
    cin>>a[i];
    st.insert({-a[i],i});
  }

  for(auto [x, idx] :  st){
    x = -x;
    if(idx<n-1 && idx> 0 && a[idx]< a[idx+1] && a[idx] < a[idx-1]){
      a[idx+1] = a[idx-1] = a[idx];
    }
  }

  sum = accumulate(a.begin(), a.end(), 0ll);
  cout << sum << endl;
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