/**
 *    author: Anicetus_7
 *    created: 2026-11-14 17:42:28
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
  int n;cin>>n;

  vector<int> a(n); for(auto& x : a)cin>> x;
  vector<int> b(n); for(auto& x : b)cin>> x;
  // set<int> sta(a.begin(), a.end());
  // set<int> stb(b.begin(), b.end());

  if(a == b){
    cout << "Yes\n";
    return;
  }
  // if(sta != stb){
  //   cout << "No\n";
  //   return;
  // }


  int ptra=0,  ptrb=0;
  while(ptra <n && ptrb < n && a[ptra] == b[ptrb]){
    ptra++, ptrb++; 
  }
  int sa=n-1,  sb=n-1;
  while(sa >=0 && sb >=0 && a[sa] == b[sb]){
    sa--, sb--; 
  }


  vector<int> ma, mb;
  while(ptra <= sa && ptrb <= sb){
    ma.push_back(a[ptra++]);
    mb.push_back(b[ptrb++]);
  }

  // if(ma.front() != mb.back() && ma.back() != mb.front()){
  //   cout << "No\n";
  //   return;
  // }
  // debug(ma, mb);

  int flag = 1;
  if(ma.front() == mb.back()){
    int f= 0;
    for(int i =1;i <ma.size(); i++){
      if(ma[i] != mb[i-1]){
        f = 1;
        break;
      }
    }
    // cout << "here";
    if(!f)flag =0;
  }
  if(!flag){
    cout << "Yes\n";
    return;
  }
  if(ma.back() == mb.front()){
    int f= 0;
    for(int i =1;i <mb.size(); i++){
      if(ma[i-1] != mb[i]){
        f = 1;
        break;
      }
    }
    // cout << "there";
    if(!f)flag = 0;
  }
  if(flag)cout << "No\n";
  else cout << "Yes\n";

  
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