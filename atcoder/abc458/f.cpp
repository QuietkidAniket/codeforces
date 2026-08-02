/**
 *    author: Anicetus_7
 *    created: 2026-05-16 18:33:12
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
#define MOD (int)(998244353)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());


template<typename T>
class matrix{
  public:
  vector<vector<T>> mat;
  int n, m;
  matrix(int n_, int m_, int val): n(n_) , m(m_){
    mat.assign(n, vector<T>(m,val));
  }
  matrix(const vector<vector<T>>& other): n((int)other.size()), m((int)other[0].size()){
    this->mat = other;
  }

  // copy constructor
  matrix(const matrix& other): n(other.n), m (other.m), mat(other.mat) {}

  // copy assignment
  matrix& operator=(const matrix& other){
    if(this != &other){
      n = other.n;
      m = other.m;
      mat = other.mat; // trigger's std::vector's deep copy
    }
    return *this;
  }


  // move constructor
  matrix(matrix&& other) : m(other.m),  n (other.n), mat(std::move(other.mat)) {
    other.n = other.m = 0;
  }

  // move assignment
  matrix& operator=(matrix&& other) noexcept{
    if(this != &other){
      n = other.n;
      m = other.m;
      mat = std::move(other.mat);
      other.n = other.m =0; 
    }
    return *this;
  }

  static matrix identity(int n_){
    matrix id(n_, n_, 0);
    for(int i =0 ; i <n_ ;i++){
      id.mat[i][i] = 1;
    }
    return id;
  }

  matrix operator*(const matrix& other) const{
    assert(this->m == other.n);
    matrix<T> res(this->n, other.m, 0);
    for(int i =0 ; i < n ; i++){
      for(int k =0; k < m; k++){
        if(this->mat[i][k] == 0)continue; // cache optimization
        for(int j = 0 ; j < m; j++){
          res.mat[i][j] += this->mat[i][k]  * other.mat[k][j];
          res.mat[i][j] %= MOD;
        }
      }
    }
    return res;
  }

  matrix modPow(int exp){
    matrix<T> res = identity(n);
    matrix<T> base = *this;
    while(exp > 0 ){
      if(exp&1)res = res * base;
      base = base * base;
      exp >>=1;
    }
    return res;
  };

};

vector<vector<int>> trie;
vector<int> terminal;
vector<int> bad;
int node_cnt;
void init_trie(){
  trie.assign(1, vector<int>(26, 0));
  terminal.assign(1, 0);
  bad.assign(1, 0);
  node_cnt= 1;
}

void insert_trie(string& a){
  int cur = 0;
  for(char ch : a){
    int c = ch-'a';
    if(trie[cur][c] == 0){
      trie[cur][c] = node_cnt++;
      trie.push_back(vector<int>(26,0));
      terminal.push_back(0);
      bad.push_back(0);
    }
    cur = trie[cur][c];
  }
  terminal[cur]++;
  bad[cur]=1;
}


vector<int> fail;
void build_automata(){
  fail.assign(node_cnt, 0);
  queue<int> q;
  for(int c= 0; c < 26; c++){
    if(trie[0][c] != 0){ // initial transitions
      q.push(trie[0][c]);
    }
  }
  while(!q.empty()){
    int u = q.front();
    q.pop();
    terminal[u] += terminal[fail[u]];
    bad[u] |= bad[fail[u]];

    for(int c =0; c< 26; c++){
      if(trie[u][c] != 0){
        fail[trie[u][c]] =  trie[fail[u]][c];
        q.push(trie[u][c]);
      }else{
        trie[u][c] = trie[fail[u]][c];
      }
    }
  }
}


void Solve(){
  // We build a Trie out of all the given strings which cannot be present in the string
  // then we build the Aho Corasick Automata using BFS
  // Dynamic Programming recurrence:
  // dp[i][j] = no. of valid paths of length i which leave us standing on node 'j'
  // dp[i+1][v] = sum of all dp[i][u]
  // such that trie[u][x] = v exists and bad[v] = 1
  // final answer for N-length paths : sum of all dp[N][v] where v is all characters
  // But since N <= 1e9
  // Matrix exponentiation is used for the transition matrix 
  // which is just like adjacency matrix for the Aho Corasick Automata
  // automata's nodes have all outward edges defined for all characters
  // hence can be treated as a directed graph
  // and where bad[u] = 1 means 0 for all weights across all edges from the node
  // now on matrix exponentiation of the transition matrix 
  // we get the number of paths till each node from other nodes
  int n,k; cin>>n>>k;
  init_trie();
  string s;
  for(int i =0 ;i <k; i++)cin>>s, insert_trie(s);

  build_automata();

  matrix<int> T(node_cnt, node_cnt,0);
  for(int u = 0; u <node_cnt; u++){
    if(bad[u])continue;
    for(int v=0; v < 26; v++){
      if(bad[trie[u][v]])continue;
      T.mat[u][trie[u][v]]++;
    }
  }

  auto res = T.modPow(n);
  int ans = 0;
  for(int i =0;i < node_cnt; i++){
    ans += res.mat[0][i];
    ans %= MOD;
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