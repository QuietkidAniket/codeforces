/**
 *    author: Anicetus_7
 *    created: 2026-03-29 20:47:30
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
  string s,t; cin>>s>>t;
  if(s ==t ){cout << "YES\n"; return;}

  // TREE leaves
  auto l = [n](string s){
    int cnt =0;
    for(int i =0 ;i < n-1; i++){
      if(s[i] == '(' && s[i+1] == ')')cnt++;
    }
    return cnt;
  };
  // enclosure level
  auto encl = [n](string s){
    int cur = 0;
    int ans = INF;
    for(int i =0 ;i < n; i++){
      if(s[i] == '(')cur++;
      else{
        if(i < n-1-cur){
          ans = min(ans, cur);
        }
        cur--;
      }
    }
    return min(n/2, ans);
  };

  if(l(s) == l(t) && encl(s) == encl(t)){
    cout << "YES\n";
  }else cout << "NO\n";

}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  cin>> t;
  for(int i = 1; i <= t; i++) 
    {
        // cout << "Case #" << i << ": \n";
        Solve();
    }
  auto end = std::chrono::high_resolution_clock::now(); 
  auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin); 
  cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n"; 
  return 0;
}