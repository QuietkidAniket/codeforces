/**
 *    author: Anicetus_7
 *    created: 2026-08-04 20:40:04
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
  string a; cin>>a;
  string b; cin>>b;
  vector<int> even(2,0), odd(2,0);
  for(int i =0;i < n; i++){
    if(i&1)odd[(a[i]-'0')%2]++;
    else even[(a[i]-'0')%2]++;
  }
  for(int i =0;i < n; i++){
    if(i&1)odd[(b[i]-'0')%2]--;
    else even[(b[i]-'0')%2]--;
  }
  if(!(odd[0] == 0 && odd[1] == 0 && even[1] == 0 && even[0] == 0)){
    cout << "-1\n";
    return;
  }

  auto f = [](string& a, string& b){
    int n = a.size();
    vector<int> idx1, idx2;
    for(int i =0 ;i < n; i++){
      if(a[i] == '1')idx1.push_back(i);
      if(b[i] == '1')idx2.push_back(i);
    }
    int cnt =0 ;
    for(int i =0 ; i < idx1.size(); i++){
      cnt+= abs(idx1[i] - idx2[i]);
    }
    return cnt;
  };
  string o1,o2, e1, e2;
  for(int i =0 ;i <n; i+=2){  
    o1.push_back(a[i]);
    o2.push_back(b[i]);
  }
  for(int i =1;i <n; i+=2){
    e1.push_back(a[i]);
    e2.push_back(b[i]);
  }

  cout << (int)(f(o1, o2) +  f(e1, e2)) <<endl;
  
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