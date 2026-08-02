/**
 *    author: Anicetus_7
 *    created: 2026-05-16 17:54:39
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

#undef int
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

template<typename T>
using mset = tree<
   pair<T, int>, 
   null_type,
   less<pair<T, int>>,
   rb_tree_tag,
   tree_order_statistics_node_update>;


void Solve(){
  int x,q; cin>>x>>q;
  mset<int> st;
  st.insert({x,1});
  int cnt =2;
  for(int i= 1; i <=q; i++){
    int a, b;
    cin>>a>>b;
    st.insert({a, cnt++});
    st.insert({b, cnt++});
    cout << (int)st.find_by_order(i)->first << endl;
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