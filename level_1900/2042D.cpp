/**
 *    author: Anicetus_7
 *    created: 2026-06-15 22:57:52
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
  vector<tuple<int,int,int>> a(n);
  map<pair<int,int>,int> mp;
  for(int i =0 ;i< n; i++){
    int l,r;
    cin>>l>>r;
    a[i] = {l,r,i};
    mp[{l,r}]++;
  }

  sort(a.begin(), a.end(), [](tuple<int,int,int>& x, tuple<int,int,int>& y){
    if(get<0>(x)  == get<0>(y))return get<1>(x) > get<1>(y);
    return get<0>(x) < get<0>(y);
  });
  set<int> st;
  vector<int> ans(n);
  for(int i =0 ;i <n; i++){
    if(mp[{get<0>(a[i]), get<1>(a[i])}] > 1){
      ans[get<2>(a[i])] = 0;
      st.insert(get<1>(a[i]));
      continue;
    }
    auto pos = st.lower_bound(get<1>(a[i]));
    int res = 0;
    if(pos != st.end()){
      res = (*pos - get<1>(a[i]) );
    }
    ans[get<2>(a[i])] += res;
    st.insert(get<1>(a[i]));
  }
  sort(a.begin(), a.end(), [](tuple<int,int,int>& x, tuple<int,int,int>& y){
    if(get<1>(x)  == get<1>(y))return get<0>(x) > get<0>(y);
    return get<1>(x) < get<1>(y);
  });

  st.clear();
  for(int i =n-1;i >=0; i--){
    if(mp[{get<0>(a[i]), get<1>(a[i])}] > 1){
      ans[get<2>(a[i])] = 0;
      st.insert(get<0>(a[i]));
      continue;
    }
    auto pos = st.upper_bound(get<0>(a[i]));
    int res = 0;
    if(pos != st.begin()){
      pos--;
      res = (get<0>(a[i]) - *pos);
    }
    ans[get<2>(a[i])] += res;
    st.insert(get<0>(a[i]));
  }
  for(auto x : ans){
    cout <<x << endl;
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