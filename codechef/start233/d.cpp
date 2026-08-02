/**
 *    author: Anicetus_7
 *    created: 2026-04-10 17:33:00
 * 
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  int n; cin>>n;
  vector<pair<int,int>> a(3*n); // {val, ind}

  for(int i =0 ; i < n; i++){
    for(int j =0 ; j < 3; j++)cin>>a[i*3+j].first, a[3*i + j].second = i;
  }
  sort(a.begin(), a.end());
  map<int,int> mp;
  multiset<int> val;
  int l = 0;
  int ans =INF;
  for(int r =0 ; r < 3*n; r++){
    mp[a[r].second]++;
    val.insert(a[r].first);
    while(l < r && mp[a[l].second] > 1){
      mp[a[l].second]--;
      val.erase(val.find(a[l].first));
      l++;
    }
    if(mp.size() == n)ans = min(ans, *val.rbegin() - *val.begin());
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