/**
 *    author: Anicetus_7
 *    created: 2026-07-27 14:05:11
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
#define MAX (int)(1e6+1)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

int trie[MAX][26];
int pref[MAX];
int node_cnt = 0; // root = 0

void Solve(){
  int n; cin>>n;
  vector<string> a(n);

  int tot_size=0;
  
  auto insert = [&](int idx)->void{
    int cur =0;
    string& word = a[idx];
    for(auto it = word.rbegin(); it != word.rend(); it++){
      int c = *it - 'a';
      if(trie[cur][c] == 0){
        trie[cur][c] = ++node_cnt;
      }
      cur = trie[cur][c];
      pref[cur]++;
    }
  };
  
  for(int i =0 ;i <n; i++){
    cin>>a[i];
    tot_size+= a[i].size();
    insert(i);
  }
  auto f = [&](int idx)->int{
    int cur = 0;
    int prev= 0;
    string& word = a[idx];
    int res = 0;
    for(auto it : word){
      int c = it - 'a';
      if(trie[cur][c] == 0)break;
      cur = trie[cur][c];
      res += pref[cur]; 
    }
    return res;
  };

  int ans =tot_size*2*n;
  for(int i =0 ;i <n; i++){
    ans-= 2*f(i);
  }
  cout <<ans << endl;
  
}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  // cin>> t;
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