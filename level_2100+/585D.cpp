/**
 *    author: Anicetus_7
 *    created: 2026-07-06 01:29:10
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
  vector<int> l(n), m(n), w(n);

  for(int i =0 ;i < n; i++){
    cin>>l[i]>> m[i] >> w[i];
  }

  int bounds = n/2;
  bool ans = false;
  array<int,3> low, high;
  int mx = -INF;
  map<pair<int,int>,array<int,3>> mp; 
  function<void(int,int,int, int)> f = [&](int lsum,int msum,int wsum,int pathlen){
    if(pathlen == bounds){
      if(bounds == n/2 ){
        mp[{lsum- msum, msum -wsum}] = array<int,3>({lsum, msum, wsum});
      }else{
        auto entry = mp.find({msum-lsum, wsum-msum});
        if(entry != mp.end()){
          int lsum_ = get<0>(entry->second);
          int msum_ = get<1>(entry->second);
          int wsum_ = get<2>(entry->second);
          if(lsum_ + lsum > mx){
            low = {lsum_, msum_, wsum_};
            high = {lsum, msum, wsum};
            ans = true;
            mx = lsum_ + lsum;
          }
        }
      }
      return;
    }
    // l + m
    f(lsum + l[pathlen], msum+ m[pathlen], wsum, pathlen+1);
    // m + w
    f(lsum, msum + m[pathlen], wsum+ w[pathlen], pathlen+1);
    // w + l
    f(lsum + l[pathlen], msum, wsum+ w[pathlen], pathlen+1);
  };

  f(0, 0, 0,0);
  bounds = n;
  f(0, 0, 0, n/2);
  if(!ans){
    cout << "Impossible\n";
    return;
  }
  bounds = n/2;
  function<int(int,int,int, int, vector<pair<char,char>>& path )> backtrack = [&](int lsum,int msum,int wsum,int pathlen, vector<pair<char,char>>& path){
    if(pathlen == bounds){
      if(bounds == n/2 ){
        if(array<int,3>({lsum, msum, wsum}) == low){
          for(auto& [u,w] : path) {
            cout << u <<w << endl;
          }
          return 1;
        }
        return 0;
      }else{
        if(array<int,3>({lsum, msum, wsum}) == high){
          for(auto& [u,w] : path) {
            cout << u << w << endl;
          }
          return 1;
        }
        return 0;
      }
    }
    // l + m
    path.push_back({'L', 'M'});
    if(backtrack(lsum + l[pathlen], msum+ m[pathlen], wsum, pathlen+1, path))return 1;
    path.pop_back();
    // m + w
    path.push_back({'M', 'W'});
    if(backtrack(lsum, msum + m[pathlen], wsum+ w[pathlen], pathlen+1, path))return 1;
    path.pop_back();
    // w + l
    path.push_back({'W', 'L'});
    if(backtrack(lsum + l[pathlen], msum, wsum+ w[pathlen], pathlen+1, path))return 1;
    path.pop_back();
    return 0;
  };
  vector<pair<char,char>> path;
  backtrack(0, 0, 0, 0,path);
  bounds = n;
  path.clear();
  backtrack(0, 0,0, n/2, path);
  
} 

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  // cin>> t;
  for(int i = 1; i <= t; i++) 
  {
    // cout << "Case #" << i << ": \n";
        Solve();
    }
  auto end = std::chrono::high_resolution_clock::now(); 
  auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin); 
  cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n"; 
  return 0;
}