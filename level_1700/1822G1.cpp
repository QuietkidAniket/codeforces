/**
 *    author: Anicetus_7
 *    created: 2026-04-11 18:02:51
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(1e6)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

vector<int> divs[MAX+1];

void generate(){
  for(int i = 2; i*i<= MAX; i++){
    for(int j = i; j <= MAX; j+= i)divs[j].push_back(i);
  }
}

void Solve(){
  int n; cin>>n;
  int x;
  map<int,int> f;
  vector<int> a;
  for(int i =0 ;i <n; i++){cin>>x; if(f[x]++ == 0)a.push_back(x);}
  int ans =0 ;
  for(int bn : a){ 
    if(bn <=0 )continue;
    for(auto r : divs[bn]){
      int an = bn/r;
      int cn = bn*r;
      if(cn > MAX)break;
      ans += f[bn]*f[an]*f[cn];
    }
    if(f[bn] >= 3)ans += f[bn]*(f[bn]-1)*(f[bn]-2);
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