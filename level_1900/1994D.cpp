/**
 *    author: Anicetus_7
 *    created: 2026-06-27 16:06:19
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

class DisjointSet{
public:
    vector<int> parents;
    vector<int> sizes;
    DisjointSet(int size) : parents(size), sizes(size, 1) {
        for (int i = 0; i < size; i++) { parents[i] = i; }
    }
 
    /** @return the "representative" node in x's component */
    int find(int x) {
        return parents[x] == x ? x : (parents[x] = find(parents[x]));
    }
 
    /** @return whether the merge changed connectivity */
    bool unite(int x, int y) {
        int x_root = find(x);
        int y_root = find(y);
        if (x_root == y_root) { return false; }
 
        if (sizes[x_root] < sizes[y_root]) { swap(x_root, y_root); }
        sizes[x_root] += sizes[y_root];
        parents[y_root] = x_root;
        return true;
    }
 
    /** @return whether x and y are in the same connected component */
    bool connected(int x, int y) { return find(x) == find(y); }
};

void Solve(){
  int n; cin>>n;
  vector<int> a(n+1);

  for(int i =1; i<=n ;i++)cin>>a[i];
  DisjointSet dsu(n+1);

  vector<int> mp(n+1, 0);
  vector<pair<int,int>> vec;
  cout <<"YES\n";
  for(int i =n-1;i>=1; i--){
    vector<int> b(n+1,0);
    mp.assign(n+1,0);

    for(int j = 1; j <=n; j++){
      b[j] = a[j]%i;
      if(mp[b[j]] != 0){
        if(dsu.connected(mp[b[j]], j)){
          continue;
        }else{
          vec.push_back({mp[b[j]], j});
          dsu.unite(mp[b[j]], j);
          break;
        }
      }
      mp[b[j]] = j;
    } 
  }
  reverse(vec.begin(), vec.end());
  for(auto& x: vec){
    cout << x.first << " " << x.second << endl;
  }
  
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