/**
 *    author: Anicetus_7
 *    created: 2026-03-24 12:07:16
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
  int n; cin>>n;
  vector<int> a1(n), b(n);
  for(auto& x : a1)cin>> x;
  for(auto& x : b)cin>> x;

  function<int(vector<int>&, int ,int)> findinv = [&](vector<int>& a, int l, int r)->int{
    if(l == r)return 0;
    int mid  = (l+r)>>1;
    int inv =0;
    inv += findinv(a, l, mid);
    inv += findinv(a, mid+1, r);

    vector<int> t(r-l+1);
    int p1=l, p2=mid+1;
    int ptr =0;
    /**
     * when an element from left subarray is added to the sorted array,
     * it forms inversions with the remaining elements in the left subarray
     */
    while(p1 <= mid && p2<= r){
      if(a[p1] > a[p2]){
        inv += (mid-p1+1);
        t[ptr++] = a[p2++];
      }else t[ptr++] = a[p1++];
    }
    while(p1 <= mid){
      t[ptr++] = a[p1++];
    }
    while(p2 <= r){
      inv += (mid-p1+1);
      t[ptr++] = a[p2++];
    }

    for(int i =l; i <=r; i++){
      a[i] = t[i-l];
    }
    return inv;
  };

  int res1 = findinv(a1, 0,n-1);
  int res2 = findinv(b, 0,n-1);
  if(a1!= b){
    cout << "NO\n";
  }else{
    if(res1%2 != res2%2)cout << "NO\n";
    else cout << "YES\n";
  }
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