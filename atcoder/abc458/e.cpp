/**
 *    author: Anicetus_7
 *    created: 2026-05-18 15:50:11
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

const int MAXN = 3e6;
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
  int x1, x2, x3;
  cin>>x1>>x2>>x3;

  // auto modInv = [&](int num){
  //   return modPow(num, MOD-2);
  // };
  // auto C = [&](int n, int r)->int{
  //   if(r < 0)return 0;
  //   if(r == 0)return 1;
  //   if(n< r)return 0;
  //   int num = 1, denom = 1;
  //   for(int i= 1; i<= r; i++){  
  //     num *= (n-i+1);
  //     denom *= i;
  //     num%= MOD;
  //     denom%= MOD;
  //   }
  //   return num * modInv(denom) %MOD;
  // };
  int s = x2+1;
  int lim = min(x1, s);
  int ans= 0;
  for(int i =0; i<= lim; i++){
    ans += (C(s, i) * C(x1-1, i-1))%MOD * C(s-i + x3 -1, x3)%MOD;
    ans %= MOD;
  }
  cout <<ans << endl;
}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  cin>> t;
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