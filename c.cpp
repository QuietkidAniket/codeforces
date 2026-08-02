/**
 *    author: Anicetus_7
 *    created: 2026-05-16 20:32:47
**/
#include <bits/stdc++.h>
#ifndef ONLINE_JUDGE
#include <bits/debug.h>
#else
#define DEBUG(x) 42 
#endif
using namespace std;
#define int long long
#define INF (int)LLONG_MAX
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

vector<int> dp[10][10];
int vis[10][10];

void  f(vector<int>& d, int idx, int num, vector<int>& vec){
  if(idx)vec.push_back(num);

  if(idx > 18){
    return;
  }
  
  int t = num*10 + d[0];
  f(d, idx+1, t, vec);

  t = num*10 + d[1];
  f(d, idx+1, t, vec);
};

void Solve(){
  int a, n; cin>>a>>n;
  
  vector<int> d(n);
  for(auto& x : d)cin>> x;

  int ans = INF;
  
  string s = to_string(a);
  int len = s.length();
  
  // len -1 largest
  int val = 0;
  if(len > 1){
    for(int i = 0; i < len - 1; i++){
      val = val * 10 + d.back();
    }
    if(val >= 0)ans=min(ans, abs(val-a));
    
  }
  
  // len+1 smallest
  val = d.front();
  if(!val && n>1)val = d[1];
  for (int i = 0; i < len; i++){
    val = val * 10 + d.front();
  } 
  if(val >= 0)ans=min(ans, abs(val-a));
    
  // len
  int num =0;
  bool flag = true;
  for (int i= 0; i < len;i++){
    int c= s[i]- '0';
      
    for(int k = 0;k < n; k++){
      int digit = d[k];

      if(digit < c){
        int temp = num*10 + digit;
        for(int j = i+1; j < len; j++){
          temp = temp*10 + d.back();
        }
        if(temp >= 0)ans=min(ans, abs(temp-a));
      } 
      else if(digit > c){
        int temp = num*10 + digit;
        for(int j = i+1; j < len; j++){
          temp = temp*10 + d.front();
        }
        if(temp >= 0)ans=min(ans, abs(temp-a));
      }
    }

    int f = 0;
    for(int k =0; k < n; k++){
      if(d[k] == c){
        num = num*10 + d[k];
        f = 1;
      }
    }
    if(!f){
      flag = false;
      break;
    }
  }
  
  if(flag){
    if(num >= 0)ans=min(ans, abs(num-a));
  }

  cout <<ans <<endl;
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
