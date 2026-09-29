/**
 *    author: Anicetus_7
 *    created: 2026-08-14 22:32:23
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

struct rect{
  int x1, x2, y1, y2;
};

void Solve(){
  int n;cin>>n; 

  vector<rect> vec(n);

  for(int i =0; i <n; i++){
    cin>>vec[i].x1 >> vec[i].y1 >>vec[i].x2>> vec[i].y2;
  }
  function<bool(vector<rect>&)> f=  [&](vector<rect>& a)->bool{
    // left to right
    int n = a.size();
    if(n <= 1)return true;

    sort(a.begin(), a.end(), [](rect& a1, rect& a2){
      return a1.x1 < a2.x1;
    });

    int mx_x2 = a[0].x2;
    for(int i = 0; i <n-1; i++){
      mx_x2 = max(mx_x2, a[i].x2);
      if( mx_x2 <= a[i+1].x1){ // a vertical cut can be made safely
        vector<rect> left(a.begin(), a.begin() + i+1); 
        vector<rect> right(a.begin() + i +1, a.end()); 
        return f(left) && f(right);
      }
    }
    
    // down to up
    
    sort(a.begin(), a.end(), [](rect& a1, rect& a2){
      return a1.y1 < a2.y1;
    });

    int mx_y2 = a[0].y2;
    for(int i = 0; i <n-1; i++){
      mx_y2 = max(mx_y2, a[i].y2);
      if( mx_y2 <= a[i+1].y1){ // a vertical cut can be made safely
        vector<rect> up(a.begin(), a.begin() + i+1); 
        vector<rect> down(a.begin() + i +1, a.end()); 
        return f(up) && f(down);
      }
    }

    // no cuts can be made
    return false;
  };

  if(f(vec)){
    cout << "YES\n";
  }else cout << "NO\n";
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