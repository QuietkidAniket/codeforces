/**
 *    author: Anicetus_7
 *    created: 2026-08-04 21:32:20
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
  // multiset<int> b(n);
  // for(int i =0 ;i < n; i++){
  //   int x; cin>>x;
  //   // b[i]= x;
  // }

  // sort(b.begin(), b.end());
  // int neg= 0 , pos =0;
  // vector<int> a;
  
  // while(pos < n && b[pos]<0)pos++;


  // int z= 0;
  // while(pos <n && b[pos] == 0){
  //   z++;
  //   pos++;
  // }

  
  // int lim = pos;
  // int tot = 0;
  // while( pos < n){
  //   while(neg< lim && b[neg] + tot > 0){
  //     tot += b[neg];
  //     a.push_back(tot);
  //     neg++;
  //   }

  //   if(tot > 0){
  //     while(z >0){
  //       a.push_back(tot);
  //       z--;
  //     }
  //   }
    
  //   tot += b[pos];
  //   a.push_back(tot);
  //   pos++;
  // }

  // while(neg< lim && b[neg] + tot >= 0){
  //   tot += b[neg];
  //   a.push_back(tot);
  //   neg++;
  // }

  multiset<int> b;
  for(int i = 0; i < n; i++){
      int x; cin >> x;
      b.insert(x);
  }

  vector<int> a;
  int cur = 0;
  int f = 1;
  
  for(int i = 0; i < n ; i++){
    auto it = b.lower_bound(1-cur);
    if(it == b.end()){
      f = 0; break;
    }
    cur += *it;
    a.push_back(cur);
    b.erase(it);
  }

  if(!f){
    cout << -1 << endl;
    return;
  }

  // if(a.size() !=n){
  //   cout << -1 << endl;
  //   return;
  // }

  for(int i= 0; i< n; i++){
    cout << a[i] << " ";
  }
  cout << endl;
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