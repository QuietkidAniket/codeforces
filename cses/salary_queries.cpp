/**
 *    author: Anicetus_7
 *    created: 2026-08-11 21:51:11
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
  fenwick(int n_): n(n_) {
    pref.resize(n+2,0);
  }

  void update(int idx, int delta){
    for(; idx <= n; idx +=  idx&(-idx)){
      pref[idx] += delta;
    }
  }

  int query(int idx){
    int sum =0 ;
    for(; idx>0 ;idx-= idx&(-idx)){
      sum += pref[idx];
    }
    return sum;
  }
};

void Solve(){
  int n,q; cin>>n>>q;
  
  vector<int> p(n+1,0);
  
  vector<int> vals;
  
  for(int i =1; i<=n; i++){
    cin>>p[i];
    vals.push_back(p[i]);
  }
  
  vector<tuple<char, int, int>> queries(q);
  
  
  for(int i =0 ; i <q; i++){
    char c; cin>> c;
    if(c == '!'){
      int idx, val; cin>>idx>>val;
      queries[i] = {c,idx,val};
      vals.push_back(val);
    }else{
      int a, b; cin>>a>>b;
      queries[i] = {c,a,b};
      vals.push_back(a);
      vals.push_back(b);
    }
  }
  
  sort(vals.begin(), vals.end());
  vals.erase(unique(vals.begin(), vals.end()), vals.end());
  auto coord = [&](int idx){
    return lower_bound(vals.begin(), vals.end(), idx) - vals.begin() +1ll;
  };
  fenwick tree(vals.size());

  for(int i =1; i <= n; i++){
    tree.update(coord(p[i]), +1);
  }
  // debug(ctr);
  for(int i =0 ; i <q; i++){
    auto [c, a, b] = queries[i];
    if(c == '!'){
      tree.update(coord(p[a]), -1);
      p[a] = b;
      tree.update(coord(p[a]), +1);
    }else{
      cout << tree.query(coord(b)) - tree.query(coord(a)-1) << "\n";
    }
  }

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