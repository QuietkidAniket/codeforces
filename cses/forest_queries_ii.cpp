/**
 *    author: Anicetus_7
 *    created: 2026-12-18 21:42:43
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
#define MAX (int)(1005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());


/**
 * 2D prefix sum using 2D Fenwick Tree
 */
static int a[MAX][MAX]; 
static int pref[MAX][MAX];

void update(int row,int col, int n, int delta){
  for(int r = row; r <= n; r += r&(-r)){
    for(int c = col; c <= n; c += c&(-c)){
      pref[r][c] += delta;
    }
  }
}

int query(int row, int col){
  int sum =0;
  for(int r  = row; r > 0; r -= r&(-r)){
    for(int c  = col; c > 0; c -= c&(-c)){
      sum += pref[r][c];
    }
  }

  return sum;
}


void Solve(){
  int n; cin>>n;
  int q; cin>>q;

  for(int r=1; r <=n; r++){
    string l; cin>>l;
    for(int c = 1; c <= n; c++){
      if(l[c-1] == '*'){
        a[r][c] =1;
        update(r,c,n, +1);
      }else{
        a[r][c] = 0;
      } 
    }
  }


  for(int  i =0;i <q; i++){
    int choice; cin>>choice;
    if(choice == 1){
      int r,c; cin>>r>>c;
      update(r,c,n, (a[r][c] ^= 1)? 1 : -1 );
    }else{
      int r1,c1, r2,c2; cin>>r1>>c1>>r2>>c2;
      cout << (query(r2,c2) + query(r1-1,c1-1) - query(r1-1,c2) - query(r2,c1-1)) << "\n";
    }
  } 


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