/**
 *    author: Anicetus_7
 *    created: 2026-03-23 18:39:32
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

int query(int a, int b){
  int c; 
  cout <<"? " << a << " " << b <<endl;
  cin>>c;
  if(c == a*b)return 1;
  else if(c == a*b + a)return 2;
  else return 3; // c == a*b + a+b+1
}

void Solve(){
  int l = 1, h = 999;

  // ternary search 
  while(l <= h){
    int mid1 = (h-l)/3 + l;
    int mid2 = h - (h-l)/3;
    int res = query(mid1, mid2);
    if(res == 1)l = mid2+1;
    else if(res == 2)l = mid1+1, h = mid2-1;
    else if(res == 3)h = mid1-1;
  }
  cout << "! " << l << endl;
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