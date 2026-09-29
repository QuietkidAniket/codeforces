/**
 *    author: Anicetus_7
 *    created: 2026-08-11 21:05:01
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

class fenwick{
    vector<int> pref;
    int n;
    public:
    fenwick(int n_): n(n_) {
        pref.resize(n+2,0);
    }

    void update(int idx, int val){
        for(;idx<= n; idx += idx&(-idx)){
            pref[idx] += val;
        }
    }

    int find_kth(int idx){
        // binary jumping in fenwick tree
        int cur = 0;
        for(int bit = 18; bit >= 0; bit--){
            if(cur + (1<<bit) < n && pref[cur+(1<<bit)] < idx){
                cur += (1<<bit);
                idx -= pref[cur];
            }
        }
        return cur+1;
    }
};

void Solve(){
    int n; cin>>n;
    vector<int> a(n+1, 0);
    fenwick tree(n);

    for(int i=1;i <=n; i++){
        cin>>a[i];
        tree.update(i, 1);
    }

    for(int i =0; i <n; i++){
        int idx;cin>>idx;
        int pos =tree.find_kth(idx);
        cout << a[pos] << " ";
        tree.update(pos, -1);
    }
    
}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
//   cin>> t;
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