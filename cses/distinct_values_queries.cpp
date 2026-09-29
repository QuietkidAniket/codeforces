/**
 *    author: Anicetus_7
 *    created: 2026-08-15 11:52:57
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
    }
  }

  int query(int idx){
    int sum =0 ;
    for(; idx> 0; idx-= idx&(-idx)){
      sum += pref[idx];
    }
    return sum;
  }

};

struct query{
  int l, r, idx;
  bool operator<(const query& b) const{
    return r < b.r;
  }
};


void Solve(){
  int n,q; cin>>n>>q;
  vector<int> a(n+1); 
  for(int i =1; i<=n ; i++)cin>>a[i];

  vector<query> queries(q);
  
  for(int i =0 ;i < q; i++){
    int l,r; cin>>l>>r;
    queries[i] = {l,r, i};
  }
  
  sort(queries.begin(), queries.end());
  
  map<int,int> last_idx;

  // storees 1 at indices where elements have their most recent position
  fenwick tree(n);  
  vector<int> ans(q);
  
  int ptr =0;
  // iterate through every a[i]
  for(int i =1; i<=n; i++){
    if(last_idx.count(a[i]))tree.update(last_idx[a[i]], -1);
    last_idx[a[i]] = i;
    tree.update(i, +1);

    // for the queries ending at i
    while(ptr < q && queries[ptr].r == i){
      ans[queries[ptr].idx] = tree.query(queries[ptr].r) - tree.query(queries[ptr].l -1);
      ptr++;
    }
  }

  for(int i =0 ;i <q; i++){
    cout << ans[i] << '\n';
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