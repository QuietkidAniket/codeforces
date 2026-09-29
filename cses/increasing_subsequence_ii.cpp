/**
 *    author: Anicetus_7
 *    created: 2026-08-15 02:55:34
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

class fenwick{
  vector<int> pref;
  int n;
  public:
  fenwick(int n_) : n(n_) {
    pref.resize(n+2,0);
  }

  void update(int idx, int val){
    for(;idx <=n; idx += idx&(-idx)){
      pref[idx] += val;
      pref[idx] %= MOD;
    }
  }

  int query(int idx){
    int sum =0 ;
    for(; idx> 0; idx-= idx&(-idx)){
      sum += pref[idx];
      sum %= MOD;
    }
    return sum;
  }

};

void Solve(){ 
  int n; cin>>n;
  vector<int> a(n); 
  for(auto& x : a)cin>> x;

  vector<int> vec(a.begin(), a.end());
  sort(vec.begin(), vec.end());
  vec.erase(unique(vec.begin(), vec.end()), vec.end());
  
  auto coord = [&](int x){
    int pos = lower_bound(vec.begin(), vec.end(), x) - vec.begin();
    return pos+1;
  };

  // If dp[x] -> no. of sequences ending with number x 
  // Fenwick tree storing the prefix 
  // sum of dp[x] over coordinate-compressed values x = rank(a[j])

  fenwick tree((int)vec.size());
  int ans =0;
  for(int i =0; i <n; i++){
    int res = tree.query(coord(a[i])-1) +1;
    res %= MOD;
    ans +=  res;
    ans %= MOD;
    tree.update(coord(a[i]), res);
  }
  cout <<ans <<endl;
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