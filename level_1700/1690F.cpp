/**
 *    author: Anicetus_7
 *    created: 2026-04-14 10:28:08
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
  string s; cin>>s;
  vector<int> p(n+1);
  for(int i=1;i<=n;i++)cin>>p[i];
  int ans = 1;
  auto lcm = [](int a, int b){
    return a/gcd(a,b) * b;
  };
  vector<int> vis(n+1,0);
  for(int nd =1; nd <=n; nd++){
    if(vis[nd])continue;
    int cur =nd;
    int len =1;
    string res = "";
    while(!vis[cur]){
      vis[cur] = 1;
      res.push_back(s[cur-1]);
      cur = p[cur];
      len++;
    }
    int replen = 1;
    string rot = res;
    rotate(rot.begin(), rot.begin()+1, rot.end());
    while(rot != res && replen < len){
      replen++;
      rotate(rot.begin(), rot.begin()+1, rot.end());
    }
    len = min(len, replen);
    ans = lcm(ans, len);
  }
  cout <<ans << endl;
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