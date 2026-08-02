/**
 *    author: Anicetus_7
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
int modPow(int base, int exp) {
	int res = 1;
	while (exp > 0) {
	    if (exp & 1ll) res = (res * base) % MOD;
	    base = (base * base) % MOD;
	    exp >>= 1ll;
	}
	return res;
}
void Solve(){
	int n; cin>>n;
	int res = 1;
	int t = n;
	for(int i=2; i*i <= n; i++){
	    if(n%i)continue;
		int alpha = 0;
	    while(n%i==0){
			n /= i;
			alpha++;
		}   
		res *= modPow(i, max(alpha/t,1ll));
	}
	res *= modPow(n, max(n/t,1ll));
	cout << res << endl;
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
