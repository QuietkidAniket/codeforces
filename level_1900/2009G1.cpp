/**
 *    author: Anicetus_7
 *    created: 2026-06-22 19:39:44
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
  int n,k,q; cin>>n>>k>>q;
  vector<int> a(n), b(n);
  for(int i =0; i <n; i++){
    cin>>a[i];
    b[i] = a[i] -i;
  }

  map<int,int> mp;

  multiset<int> st;
  for(int i = 0 ;i<n;i++){
    st.insert(0);
  }
  for(int i =0;i < k; i++){
    st.erase(st.find(mp[b[i]]));
    mp[b[i]]++;
    st.insert(mp[b[i]]);
  }
  vector<int> ans;
  ans.push_back(k- *st.rbegin());
  for(int i =k;i< n; i++){
    st.erase(st.find(mp[b[i]]));
    mp[b[i]]++;
    st.insert(mp[b[i]]);

    st.erase(st.find(mp[b[i-k]]));
    mp[b[i-k]]--;
    st.insert(mp[b[i-k]]);

    ans.push_back(k- *st.rbegin());
  }

  for(int i =0 ;i <q;i++){
    int l,r ; cin>>l>>r;
    cout << ans[l-1] << endl;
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