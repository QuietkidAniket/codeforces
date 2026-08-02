/**
 *    author: Anicetus_7
 *    created: 2026-05-06 01:04:34
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

class Node{
  public:
  int pos;
  Node* next[11]= {nullptr};
  Node(int pos) : pos(pos){}

};

class Trie{
  public:
  Node* root;
  Trie(){
    root = new Node(0);
  }
  void build(vector<int>& a){
    if(a.empty())return;
    Node* cur = root;
    for(int x: a){
      if(cur->next[x] == nullptr)cur->next[x] = new Node(x);
      cur = cur->next[x];
    }
  }
  int find(vector<int>& a){
    if(a.empty())return 0;
    Node* cur = root;
    int depth = 0;
    for(int x : a){
      if(cur->next[x] != nullptr)cur = cur->next[x], depth++;
      else break;
    }
    return depth;
  }
};


void Solve(){
  int n; cin>>n;
  int m; cin>>m;
  vector<vector<int>> a(n, vector<int>(m));
  for(auto& vec:  a){
    for(auto& x : vec){
      cin>>x;
    }
  }
  Trie obj;
  for(int i =0 ;i < n; i++){
    vector<int> b(m);
    for(int j =0; j <m; j++){
      b[a[i][j]-1] = j+1;
    }
    obj.build(b);
  }
  for(int i =0; i < n; i++){
    cout << obj.find(a[i]) <<" ";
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