/**
 *    author: Anicetus_7
 *    created: 2026-06-24 21:51:16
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
  int n;cin>>n;
  vector<int> a(n+1); 
  vector<int> last(n+1,0);
  int k = 0;

  for(int i = 1; i<= n; i++)
  {
    cin>>a[i];
    if(last[a[i]] == 0){
      k++;
    }
    last[a[i]] = i;
  }
  
  set<pair<int,int>> lastpos;
  for(int i =1; i <=n; i++){
    if(last[a[i]] == i)lastpos.insert({last[a[i]], a[i]});
  }
  int r = 1;  // right bound 
  int i = 0;  // index of last picked element
  priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> mn; 
  priority_queue<pair<int,int>> mx; 
  vector<int> b;
  vector<bool> vis(n+1,false);

  // keep only those elems which are within a[i+1, min(last[x])] 
  for(int j =1; j <= k; j++){
    int lim = lastpos.begin()->first;  
    // expand the valid window of elements to a[i+1 .... min(last[x]) ]
    while(r<= lim){
      if(!vis[a[r]]){ // dont pick the ones which have already been picked
        mx.push({a[r], -r}); // - r guarantees smallest r is taken instead of largest r
        mn.push({a[r], r});
      }
      r++;
    }

    if(j%2){ // choose the largest number ( for smallest negative no.)
        while(!mx.empty()){
          auto [val, idx] = mx.top();
          idx = -idx;
          if(idx <= i || vis[val]){
            mx.pop();
          }else{
            b.push_back(val);
            vis[val] = true;
            lastpos.erase({last[val], val}); // erase the last position if this is one of them
            i = idx;
            mx.pop();
            break;
          }
        }
    }else{
      while(!mn.empty()){
        auto [val, idx] = mn.top();
        if(idx <= i || vis[val]){
          mn.pop();
        }else{
          b.push_back(val);
          vis[val] = true;
          lastpos.erase({last[val], val}); // erase the last position if this is one of them
          i = idx;
          mn.pop();
          break;
        }
      }
    }
  }

  cout << k<< endl;
  for(int i=0; i <k; i++){
    cout << b[i] <<" ";
  }
  cout <<endl;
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