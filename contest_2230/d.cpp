/**
 *    author: Anicetus_7
 *    created: 2026-05-18 21:09:43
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
  vector<int> a(n); for(auto& x : a)cin>> x;
  vector<int> b(n); for(auto& x : b)cin>> x;

  // n+1-> dummy value, outside segment

  vector<int> sa(n+1,n), sb(n+1,n); // stores the suffix's most recent occurence of each element
  vector<int> vec(n+2,0);
  int ans= 0;
  for(int i =n-1; i >=0; i--){
    sa[a[i]] = i, sb[b[i]] = i;
    if(a[i] == b[i]){
      int T = a[i] + 1;
      int nexta = T<=n? sa[T] : n;
      int nextb = T<=n? sb[T] : n;

      if(nexta == nextb && nexta < n){
        vec[i] =  (nexta-i) +  vec[nexta]; // also add the next segment
      }else{
        vec[i] = min(nexta, nextb) - i;
      }
    }
    // Base condition for (1,1) pair
    int T= 1;
    int nexta = T<=n? sa[T] : n;
    int nextb = T<=n? sb[T] : n;

    if(nexta == nextb && nexta < n){
      ans += (nexta-i) +  vec[nexta]; // also add the next segment
    }else{
      ans += min(nexta, nextb) - i;
    }
  }
  cout << ans << endl;
  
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