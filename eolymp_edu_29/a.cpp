/**
 *    author: Anicetus_7
 *    created: 2026-03-29 13:46:24
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  int n,k; cin>>n>>k;
  vector<pair<int,int>> a(n),b(n);
  vector<int> z(n);
  for(int i =0 ; i < n; i++){
    cin>>a[i].first;
    z[i] = a[i].first;
    a[i].second = i;
  }
  for(int i =0 ; i < n; i++){
    cin>>b[i].first;
    b[i].second = i;
  }

  sort(a.rbegin(), a.rend());
  int sum = 0;
  set<int> st;
  for(int i =0 ;i< k; i++)sum+= a[i].first, st.insert(a[i].second);

  int ans = 0;
  for(int i =0 ; i <n ;i++){
    if(st.count(b[i].second)){
      sum -= z[b[i].second];
      sum += a[k].first;
      ans = max(ans, sum * b[i].first);
      sum += z[b[i].second];
      sum -= a[k].first;
    }else{
      ans = max(ans, sum * b[i].first);
    }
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