/**
 *    author: Anicetus_7
 *    created: 2026-07-10 09:13:45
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

vector<int> primes;
vector<bool> sieve(MAX,true);
void generate(){
  sieve[1] = false;
  for(int i =2; i*i<MAX; i++ ){
    if(sieve[i]){
      primes.push_back(i);
      for(int j = i*i; j< MAX; j+=i){
        sieve[j] = false;
      }
    }
  }
}

void Solve(){
  int n; cin>>n;
  
  int sum =0;
  for(int p : primes){
    int alpha  = 0;
    while(n%p == 0){
      n /= p;
      alpha++;
    }
    // debug(alpha, p);
    sum += p * alpha;
    if(p <= 1)break;
  }
  cout <<sum <<endl;
  
}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  cin>> t;
  generate();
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