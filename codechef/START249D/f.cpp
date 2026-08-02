/**
 *    author: Anicetus_7
 *    created: 2026-07-30 08:07:39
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
  int n;  cin>>n;
  vector<int> p(n); 
  set<int> st;
  for(auto& x : p){
    cin>>x;
    st.insert(x);
  }
  sort(p.begin(), p.end());
  set<int> nst = st;
  int ans = INF;
  for(int l =0; l <n ;l++){
    for(int r =l; r<n; r++){
      int mnb=p[l];
      int mxb=p[r];
      nst.erase(p[r]);
      vector<int> z(nst.begin(), nst.end());
      // range 
      int k = z.size();
      if(k < 2)continue;
      for(int i =0; i < k-1; i++){
        int mna = z[0], mxa = z[i], mnc = z[i+1], mxc=  z[k-1];
        ans = min(ans, max(abs(2*mxb - (mna+mnc)),abs(2*mnb- (mxa+mxc)) ));
      }
      
      // single a selection
      for(int i =0; i <k; i++){
        int mna = z[i], mxa= z[i];
        int mnc = z[(i==0?1:0)];
        int mxc = z[(i==k-1?k-2:k-1)];  
        ans = min(ans, max(abs(2*mxb - (mna+mnc)),abs(2*mnb- (mxa+mxc)) ));
      }
    }
    nst = st;
  }
  
  cout << ans << endl;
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