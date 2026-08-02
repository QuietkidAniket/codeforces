/**
 *    author: Anicetus_7
 *    created: 2026-03-28 20:36:01
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  int n,k; cin>>n>>k;
  vector<int> a(n), b(n);

  for(auto& x : a)cin>> x;
  for(auto& x : b)cin>> x;

  set<int> st;
  for(int i =0;i <n; i++){
    if(b[i]== -1)continue;
    if(st.count(b[i]) || (b[i] > n || b[i] < 1)){
      cout << "NO\n";
      return;
    }else st.insert(b[i]);
  }
  vector<int> inv(n+1,0);
  for(int i =0 ;i < n; i++){
    inv[a[i]] = i;
  }
  auto c = [&](int x){
    return x < (n-k) || x>=k;
  };
  for(int i =0 ;i <n;i++){
    if(b[i] !=-1 && inv[b[i]] != i && (c(inv[b[i]]) || c(i)) ){
      cout << "NO\n";
      return;
    }
  }
  
  cout << "YES\n";
  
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