/**
 *    author: Anicetus_7
 *    created: 2026-06-05 23:10:53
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
#define OFF (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  int n,m,q; cin>>n>>m>>q;
  int sa = 0, sb = 0;
  vector<int> a(n); for(auto& x : a){cin>> x; sa+= x;}
  vector<int> b(m); for(auto& x : b){cin>> x; sb += x;}
  vector<bool> mpa(OFF*2+1, false);
  vector<bool> mpb(OFF*2+1,false);
  for(int i= 0; i <n; i++){
    if(sa-a[i]<=OFF && sa -a[i] >=-OFF )mpa[sa- a[i] + OFF] = true;
  }
  for(int i= 0; i <m; i++){
     if(sb-b[i]<=OFF && sb -b[i] >=-OFF )mpb[sb- b[i] + OFF] = true;
  }
  auto check  = [&](int a, int b){
    return a>=-OFF && a<=OFF && mpa[OFF+a] && b>=-OFF && b<=OFF && mpb[OFF+b];
  };
  for(int i = 0; i < q; i++){
    int x; cin>>x;
    bool flag= false;
    if(x == 0){
      if(mpa[OFF] || mpb[OFF]){
        cout << "YES\n";
      }else cout << "NO\n";
      continue;
    }
    for(int div = 1; div*div<= abs(x); div++){
      if(x%div == 0){
        int div2 = abs(x)/div;
        if(x >0){
          if(check(div, div2) || check(-div, -div2) || check(div2,div) || check(-div2,-div)){
            cout << "YES\n";
            flag = true;
            break;
          }
        }else{
          if(check(div, -div2) || check(-div, div2) || check(div2,-div) || check(-div2,div)){
            cout << "YES\n";
            flag = true;
            break;
          }
        }
      }
    }
    if(!flag)cout << "NO\n";
  }
  
}
