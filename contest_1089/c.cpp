/**
 *    author: Anicetus_7
 *    created: 2026-03-29 21:11:04
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  int n; cin>>n;
  vector<int> a(n), b(n);
  for(auto& x : a)cin>> x;
  for(auto& x : b)cin>> x;
  auto lcm = [&](int a, int b){
    return a*b/gcd(a, b);
  };
  int cnt =0;
  for(int i = 0; i <n; i++){
    int g1 = 1;
    int g2 = 1;
    if(i >0)g1 = gcd(a[i], a[i-1]);
    if(i <n-1) g2 = gcd(a[i], a[i+1]);
    if(lcm(g1, g2) < b[i])cnt++;
  }
  cout << cnt << endl;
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