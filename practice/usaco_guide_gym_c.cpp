/**
 *    author: Anicetus_7
 *    created: 2026-06-29 08:50:41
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
  vector<int> a(n+1);
  for(int i=1; i <= n ;i++)cin>>a[i];
  vector<int> b(n+1);
  for(int i=1; i <= n ;i++)cin>>b[i];

  vector<int> inv(n+1);
  for(int i =1;i <=n; i++){
    inv[b[i]] = i;
  }

  // Lower bound based on inverse permutation sequence relation
  // on the same sequence sorted LIS array
  auto lb  = [&](int target, vector<int>& lis)->int{
    int l = 0, h= (int)lis.size()-1;
    while(l <=h ){
      int mid = (l+h)>>1;
      if(inv[lis[mid]] >= inv[target]){
        h = mid-1;
      }else l = mid+1;
    }
    return l;
  };

  // Patience Sorting
  vector<int> lis;
  for(int i= 1; i <=n; i++){
    int pos = lb(a[i], lis);
    if(pos == lis.size()){
      lis.push_back(a[i]);
    }else{
      lis[pos] = a[i];
    }
  }
  cout << (int)lis.size() <<endl;


  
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