/**
 *    author: Anicetus_7
 *    created: 2026-08-25 21:27:05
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
#define MAX (int)(100005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

vector<int> mu(MAX+1,1);
vector<int> sieve(MAX+1,1);
vector<vector<int>> divs(MAX+1);

void generate(){
  mu[1] = 1;
  sieve[1] = 0;
  for(int i=1; i<=MAX;i++){
    for(int j =i; j<= MAX;j+=i)divs[j].push_back(i);
  }
  for(int i=1; i<= MAX;i++){
    if(sieve[i]){
      for(int j = i; j<=MAX;j+=i){
        sieve[j] = (j==i);
        mu[j] *= -1;
      }

      for(int j=i*i; j<=MAX; j+= i*i){
        mu[j] = 0;
      }
    }
  }
}

const int MAXN = 2e5 + 5;
static int fact[MAXN+1], invfact[MAXN+1];
int modPow(int base, int exp) {
  int res = 1;
  while (exp > 0) {
      if (exp & 1ll) res = (res * base) % MOD;
      base = (base * base) % MOD;
      exp >>= 1ll;
  }
  return res;
}

int modinv(int a) {
    return modPow(a, MOD - 2);
}
static bool flag = false;
void precompute_combinations(){
    fact[0] = invfact[0] = 1;
    for(int i = 1; i <= MAXN; i++) {
        fact[i] = fact[i - 1] * i % MOD;
      }
    
    invfact[MAXN] = modinv(fact[MAXN]);
    for(int i = MAXN-1; i >= 0;i--){
      invfact[i] = invfact[i+1]*(i+1) % MOD;
    }
}
int C(int n, int r) {
    if(!flag){precompute_combinations();flag = true;}
    if(r < 0 || r > n) return 0;
    return fact[n] * invfact[r] % MOD * invfact[n - r] % MOD;
}
// _________________ dont forget to run precompute_combinations() !______________

void Solve(){
  int n,f; cin>>n>>f;
  int ans= 0;
  for(int d: divs[n]){
    // debug(n,d);
    ans += mu[d]*C(n/d -1, f-1);
    ans = (ans%MOD + MOD)%MOD;
  }
  cout << ans << endl;
}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  cin>> t;
  generate();
  precompute_combinations();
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