/**
 *    author: Anicetus_7
 *    created: 2026-06-28 20:07:20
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
  int n,c; cin>>n>>c;
  vector<pair<int,int>> a(n), b(n);
  for(int i= 0 ; i <n; i++){
    cin>>a[i].first;
    a[i].second = i;
  }
  for(int i= 0 ; i <n; i++){
    cin>>b[i].first;
    b[i].second = i;
  }
  int res = 0;
  for(int i =0 ;i < n; i++ ){
    if(a[i].first < b[i].first){res = INF; break;}
    else res += a[i].first- b[i].first;
  }
  sort(a.begin(), a.end());
  sort(b.begin(), b.end());
  
  int reorder = 0, f = 0;
  int cnt =0 ;
  for(int i =0 ;i < n; i++){
    if(a[i].first < b[i].first){
      f= 1;
      break;
    }else{ 
      cnt += a[i].first - b[i].first;
      if(a[i].second != b[i].second)reorder =1;
    }
  }
  if(f)cout << -1 << endl;
  else cout <<  min(cnt + (reorder?c: 0),res) <<endl;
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