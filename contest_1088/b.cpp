/**
 *    author: Anicetus_7
 *    created: 2026-03-28 20:26:26
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

vector<int> spf(MAX+1,0);

int f(int n){
  int cnt=0;
  for(int i = 1; i*i <= n; i++){
    if(n%i == 0){
      if(n/i == i){
        cnt++; 
      }else{
        cnt+=2; 
      }
    }
  }
  return cnt;
}



void Solve(){
  int x,y; cin>>x>>y; 
  if(x!=y){
    cout << f(abs(x-y)) << endl;
  }else cout << 1 << endl;

  for(int i =0 ;i < x; i++){
    cout << "1 ";
  }
  for(int i =0 ;i < y; i++){
    cout << "-1 ";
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