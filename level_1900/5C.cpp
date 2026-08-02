/**
 *    author: Anicetus_7
 *    created: 2026-07-13 22:54:12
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
  stack<int> stk;
  stk.push(-1);
  int max_len = 0;
  int ans =0;

  for(int i =0; i <n; i++){
    if(s[i] == '('){
      stk.push(i);
    }else{
      stk.pop();
      if(stk.empty()){
        stk.push(i); // mark the new start of the new substring
      }else{
        int len = i - stk.top();

        if(len > max_len){
          max_len = len;
          ans =1;
        }else if(len ==  max_len)ans++;
      }
    }
  }
  
  if(max_len== 0){
    cout << "0 1"<< endl;
  }else{
    cout << max_len << " " <<ans << endl;
  }
  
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