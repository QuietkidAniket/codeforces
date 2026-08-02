/**
 *    author: Anicetus_7
 *    created: 2026-05-26 23:08:57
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
  int n,k; cin>>n>>k;
  set<pair<int,int>> st;
  map<int,int> freq;
  vector<int> a(n);
  for(int i =0 ;i < n; i++){
    cin>>a[i];
    if(freq.find(a[i]) != freq.end())st.erase({freq[a[i]], -a[i]});
    st.insert({++freq[a[i]], -a[i]});
    if(i-k+1>=0){
      cout << -st.rbegin()->second << " "; 
      st.erase({freq[a[i-k+1]], -a[i-k+1]});
      st.insert({--freq[a[i-k+1]], -a[i-k+1]});
    }
  }
  
}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  // cin>> t;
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