/**
 *    author: Anicetus_7
 *    created: 2026-03-29 20:12:11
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
  vector<int> a(n+1), inv(n+1);
  for(int i = 1; i<= n; i++)
  {
    cin>>a[i];
    inv[a[i]] = i;
  }
  function<int(int,int)> f = [&](int l, int r)->int{
  //   if(l==r)return 1;
  //   if(l >r)return 0;
    int cnt = 0;
  //   int mxid =l;
  //   for(int i =l; i <= r;i++){
  //     if(a[i] >= i && a[i]-i >= a[mxid]-mxid){
  //       mxid = i;
  //     }
  //   }
    for(int i =l; i <= r; i++){
      if(a[i]<=i)cnt++;
    }
  //   int cnt2 = 0;
  //   for(int i =mxid; i <=r; i++){
  //     if(a[i]<=i)cnt2++;
  //   }
  //   return max(cnt+1+ f(mxid + 1, a[mxid]-1), cnt+cnt2);
  return cnt;
  };
  
  cout << f(1, n) << endl;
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