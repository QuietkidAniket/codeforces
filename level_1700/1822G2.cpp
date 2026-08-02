/**
 * author: Anicetus_7
 * created: 2026-04-12 19:01:32
**/

/**
 * @brief :  Final Submission for 1822G2
 */
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(1e6)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  int n; cin>>n;
  int tmp; 
  map<int,int> f;
  vector<int> a;
  for(int i =0 ;i <n; i++){cin>>tmp; if(f[tmp]++ == 0)a.push_back(tmp);}

  int ans =0 ;
  for(int y : a){ 
    const int f_y = f[y];
    if(f_y >= 3)ans += f_y*(f_y-1)*(f_y-2);
    
    const auto ptr_yy = f.find(y*y);
    const auto ptr_1 = f.find(1);
    if(y > 1 && y*y <= (int)1e9 && ptr_yy != f.end() && ptr_1 != f.end()){
        ans += f_y * ptr_yy->second * ptr_1->second;
    }

    if(y <= MAX){
      for(int x = 2; x*x <= y; x++){
        if(y % x == 0){
          int r = y / x;
          int z1 = y * r;
          int z2 = y * x;
          
          const auto ptr_r = f.find(r);
          const auto ptr_z2 = f.find(z2);
          if(ptr_r != f.end() && ptr_z2 != f.end()){
              ans += f_y * ptr_r->second * ptr_z2->second;
          }
          
          if(r != x){
            if(z1 <= (int)1e9){
              const auto ptr_x = f.find(x);
              const auto ptr_z1 = f.find(z1);
              if(ptr_x == f.end() || ptr_z1 == f.end()) continue;
              ans += f_y * ptr_x->second * ptr_z1->second;
            }
          }
        }
      }
    } else {
      for(int x = 2; x <= (int)1e9 / y; x++){
        if(y % x == 0){
          int r = y / x;
          int z1 = y * r;
          int z2 = y * x;
          
          const auto ptr_r = f.find(r);
          const auto ptr_z2 = f.find(z2);
          if(ptr_r != f.end() && ptr_z2 != f.end()){
              ans += f_y * ptr_r->second * ptr_z2->second;
          }
        }
      }
    }
  }
  cout << ans << "\n";
  for(int y : a) f[y] = 0;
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