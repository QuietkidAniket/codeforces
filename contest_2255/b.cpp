/**
 *    author: Anicetus_7
 *    created: 2026-08-09 20:13:47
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
#define MOD (int)(998244353)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  int n; cin>>n;
  string s; cin>>s;

  // if(n == 1){
  //   cout << 0 << endl;
  //   return;
  // }
  if(s == string(n, '?')){
    cout << 4 << endl;
    return;
  }
  // if(n == 2){
  //   if(s[0] =='?' || s[1] == '?')cout << 1 <<endl;
  //   else cout << 1 << endl;
  //   return;
  // }
  // int start = 1;
  
  // string a = s;
  // int cnt =0 ;
  // function<int(int,int,char)> gen = [&](int idx,int cur, char prev)->int{
  //   if(idx == n)return 1;
  //   int sum =0 ;
  //   if(a[idx] == '?'){
  //     a[idx] = '0';
  //     sum += gen(idx+1, cur + (a[idx] ==prev), a[idx]);
  //     a[idx] = '1';
  //     sum += gen(idx+1, cur + (a[idx] ==prev), a[idx]);
  //   }else{
  //     if((a[idx] !=prev) && cur == 1 && idx > 1)return 0;
  //     if(cur+ (a[idx] ==prev) > 2)return 0;
  //     if(a[idx] != prev)cur = 1;
  //     sum = gen(idx+1, cur+ (a[idx] ==prev), a[idx]);
  //   }
  //   return sum%MOD;
  // };

  string p1 = "", p2 = "", p3 = "", p4 = "";
  for(int i = 0; i< n; i++){
    p1.push_back((i % 4 <2) ? '0' : '1');     // 001100...
    p2.push_back(((i+1)% 4 <2) ? '0' : '1');   // 011001...
    p3.push_back(((i+2)% 4 <2) ? '0' : '1');   // 110011...
    p4.push_back(((i+3)% 4 <2) ? '0' : '1');   // 100110...
  }
  int res =0;
  auto check = [&](string p){
    for(int i =0;i <n; i++) {
      if(s[i] != '?' && s[i] !=p[i])return false;
    }
    return true;
  };
  
  res += check(p1);
  res += check(p2);
  res += check(p3);
  res += check(p4);
  cout << res << endl;
  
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