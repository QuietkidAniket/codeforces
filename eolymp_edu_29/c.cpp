/**
 *    author: Anicetus_7
 *    created: 2026-03-29 14:10:51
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
  vector<int> z(n), b(n);
  for(auto& x : z)cin>> x;
  for(auto& x : b)cin>> x;
  vector<queue<int>> idx(n+1);
  
  for(int i =0 ;i < n; i++){
    idx[b[i]].push(i);
  }
  
  struct em{int val; int target_idx;};
  vector<em> a(n);

  for(int i =0 ;i <n; i++){
    a[i] = {z[i], idx[z[i]].front()};
    idx[z[i]].pop();
  }

    function<int(int,int)> f = [&](int l, int r)->int{
      if(l >= r)return 0;
      int mid = (l+r)>>1;
      int sum = f(l, mid);
      sum += f(mid+1, r);
      vector<em> ans(r-l+1);
      vector<int> bits(30, 0);
      for(int i =l ;i <=mid; i++){
        for(int bit = 0; bit < 30; bit++){
          if(a[i].val&(1ll<<bit))bits[bit]++;
        }
      }
      int ptr1= l, ptr2 = mid+1;
      int ptr = 0;
      while(ptr1 <= mid && ptr2 <= r){
        if(a[ptr1].target_idx> a[ptr2].target_idx){
          int res = 0;
          for(int bit =0; bit <30; bit++){
            if(a[ptr2].val&(1ll<<bit)){
              res += (mid-ptr1+1 - bits[bit]) * (1ll<<bit);
            }else{
              res += bits[bit]*(1ll<<bit);
            }
          }
          sum += res;
          ans[ptr++] = a[ptr2++];
        }else{
          for(int bit =0; bit <30; bit++)if(a[ptr1].val&(1ll<<bit))bits[bit]--;
          ans[ptr++] = a[ptr1++];
        }
      }
      while(ptr1 <= mid ){
        ans[ptr++] = a[ptr1++];
      }
      while(ptr2 <= r){
        ans[ptr++] = a[ptr2++];
      }
      for(int i = l; i <=r; i++)a[i]= ans[i-l];
      return sum;
    };
    cout << f(0, n-1) <<endl;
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