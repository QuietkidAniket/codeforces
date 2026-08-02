/**
 *    author: Anicetus_7
 *    created: 2026-06-25 21:42:54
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

int phi[MAX];
vector<bool> isprime(MAX, true);
vector<int> primes;

void precomp(){
  isprime[1] = isprime[0] = false;
  phi[1] = 1;
  for(int i = 2; i< MAX; i++){
    if(isprime[i]){
      primes.push_back(i);
      phi[i] = i-1;
    }

    for(int p :  primes){
      if(i*p >= MAX)break;
      isprime[i*p] = false;
  
      if(i%p == 0){
        phi[i*p] = phi[i] * p;
        break;      // spf
      }else{
        phi[i*p] =  phi[i] * (p-1);
      }
    }
  }
}

void Solve(){
  int n; cin>>n;
  int ans =0;
  // iterate over the gcd(a,b)
  for(int g = 1; g <= n; g++){
    // now iterate over (a+b) which should be divisible by g
    for(int div = 2*g; div < n; div+=g){
      int c = n- div;
      ans += lcm(c, g)*phi[(n-c)/g]%MOD;
      ans %= MOD;
    }
  }
  cout << ans << endl;
  
}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  cin>> t;
  precomp();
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