/**
 *    author: Anicetus_7
 *    created: 2026-08-13 23:03:23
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
#define MAX (int)(500005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

class fenwick{
  vector<int> pref;
  int n;
  public:
  fenwick(int n_): n(n_){
    pref.resize(n+2);
  }

  void update(int idx, int val){
    for(; idx <=n ;idx += idx & (-idx)){
      pref[idx] += val;
    }
  }

  int find_kth(int k){
    int cur = 0;
    for(int bit = 19; bit>=0; bit--){
      if(cur + (1<<bit) <=n  && pref[cur + (1<<bit)] < k){
        cur += (1<<bit);
        k -= pref[cur];
      }
    }
    return cur + 1;
  }
};

void Solve(){
  int n,m,q; cin>>n>>m>>q;

  vector<pair<int,int>> city(m+1);
  for(int i =1; i <=m; i++)city[i].second= i;

  for(int i =0 ;i <n; i++){
    int x; cin>>x;
    city[x].first++;
  }

  vector<pair<int,int>> queries(q);
  for(int i =0 ;i <q; i++){
    cin>>queries[i].first;
    queries[i].second= i;
  }

  sort(queries.begin(), queries.end());
  sort(city.begin(), city.end());
  fenwick tree(m);
  
  vector<int> ans(q);
  int ptr =0;
  int cur =n;
  
  for(int i =1; i <m && ptr < q; i++){
    tree.update(city[i].second, +1);
    int res = (city[i+1].first - city[i].first) * i;
    while(ptr < q && queries[ptr].first <= cur + res){
      int diff = queries[ptr].first- cur;
      int pos = diff%i;
      if(pos== 0)pos = i;
      // we need pos-th city among all the i cities 
      // can be done using pbds or fenwick tree or segment tree
      ans[queries[ptr].second] = tree.find_kth(pos);
      ptr++;
    }
    cur += res;
  }
  
  while(ptr < q){
    int diff = queries[ptr].first- cur;
    int pos = diff%m;
    if(pos== 0)pos = m;
    ans[queries[ptr].second] = pos;
    ptr++;
  }

  for(int i=0; i<q; i++){
    cout << ans[i] << '\n';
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