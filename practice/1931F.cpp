/**
 *    author: Anicetus_7
 *    created: 2026-03-24 19:57:38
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
  int k; cin>>k;
  vector<set<int>> adj(n+1);
  for(int i = 0 ;i <k;i++){
    int par; cin>> par;
    if(n>1)cin>> par;
    for(int j =2; j <n; j++){
      int cur; cin>>cur;
      adj[par].insert(cur);
      par = cur;
    }
  }
  vector<int> indegree(n+1,0);
  for(int node =1; node<= n; node++){
    for(int an: adj[node])indegree[an]++;
  }
  queue<int> q;
  for(int node=1; node<= n; node++){
    if(indegree[node]==0)q.push(node);
  } 
  int cnt =0;
  while(!q.empty()){
    int node  = q.front();
    q.pop();
    cnt++;
    for(int an: adj[node]){
      if(--indegree[an]==0)q.push(an);
    }
  }
  if(cnt != n)cout << "No\n";
  else cout << "Yes\n";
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