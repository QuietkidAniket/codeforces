/**
 *    author: Anicetus_7
 *    created: 2026-08-04 21:09:35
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
  map<int,vector<int>> B;
  map<int,vector<int>> idx;
  vector<int> b(n);
  for(int i =0 ;i < n; i++){
    cin>>b[i];
    B[b[i]].push_back(i);
  }

  vector<int> a(n,0);

  if(B.begin()->first != 0){
    cout << -1 << endl;
    return;
  }
  int prev = 0;
  for(auto it = B.begin(); it != std::prev(B.end()); it++){
    auto nextit = next(it);
    if((nextit->first - it->first) % (int)it->second.size() != 0){
      cout << -1 <<endl;
      return;
    }
    int res = (nextit->first - it->first)/ (int)it->second.size();
    if(prev >= res){
      cout << -1 << endl;
      return;
    }
    for(int i :  it->second){
      a[i] = res;
    }
    prev = res;
  }

  for(auto i  : B.rbegin()->second){
    a[i] = prev+1;
  }

  for(int i =0 ; i < n; i++){
    cout << a[i] <<" ";
  }
  cout << endl;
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