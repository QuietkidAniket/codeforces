/**
 *    author: Anicetus_7
 *    created: 2026-05-18 20:15:51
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
  string s; cin>>s;
  int n = s.size();
  int cnt = 0;
  int li = -1;
  int  t2 =0 ;
  for(int i =0 ; i< n; i++){
    char c = s[i];
    if(c == '4')cnt++;
    if(c=='2')li = max(li, i), t2++;
  }
  int f1 =0 , f3=0;
  int f2 =0;
  int delta = t2;
  for(int i =0 ; i< n; i++){
    if(s[i] == '1')f1++;
    if(s[i] == '3')f3++;
    if(s[i] == '2')f2++;
    delta = min(delta, f1+f3 + (t2-f2));
  }
  cnt += delta;
  cout <<cnt <<endl;
  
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