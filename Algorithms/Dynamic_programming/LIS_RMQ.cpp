/**
 *    author: Anicetus_7
 *    created: 2026-06-28 01:53:16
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
class SegTree {
    public:
    int n;
    vector<int> seg, lazy;
    // [SWITCH] For MAX: change INF to -INF, min to max
    static constexpr int NEUTRAL = 0;

    SegTree(int _n) {
        n = _n;
        seg.assign(4 * n + 5, NEUTRAL);
        lazy.assign(4 * n + 5, 0);
    }

    void push(int l, int r, int pos) {
        if (lazy[pos] == 0) return;
        seg[pos] += lazy[pos];
        if (l != r) {
            lazy[pos * 2] += lazy[pos];
            lazy[pos * 2 + 1] += lazy[pos];
        }
        lazy[pos] = 0;
    }

    void build(const vector<int>& a, int l, int r, int pos) {
        if (l == r) {
            seg[pos] = a[l];
            return;
        }
        int mid = (l + r) / 2;
        build(a, l, mid, pos * 2);
        build(a, mid + 1, r, pos * 2 + 1);
        // [SWITCH] Change min to max here
        seg[pos] = max(seg[pos * 2], seg[pos * 2 + 1]);
    }

    void update(int l, int r, int pos, int ql, int qr, int qval) {
        push(l, r, pos);
        if (ql > r || qr < l) return;
        if (ql <= l && qr >= r) {
            seg[pos] = max(seg[pos], qval);
            // lazy[pos] += qval;
            // push(l, r, pos);
            return;
        }
        int mid = (l + r) / 2;
        update(l, mid, pos * 2, ql, qr, qval);
        update(mid + 1, r, pos * 2 + 1, ql, qr, qval);
        // [SWITCH] Change min to max here
        seg[pos] = max(seg[pos * 2], seg[pos * 2 + 1]);
    }

    int query(int l, int r, int pos, int ql, int qr) {
        push(l, r, pos);
        if (ql > r || qr < l) return NEUTRAL;
        if (ql <= l && qr >= r) return seg[pos];
        int mid = (l + r) / 2;
        // [SWITCH] Change min to max here
        return max(query(l, mid, pos * 2, ql, qr), query(mid + 1, r, pos * 2 + 1, ql, qr));
    }

    void build(const vector<int>& a) { build(a, 1, n, 1); }
    void update(int ql, int qr, int val) { update(1, n, 1, ql, qr, val); }
    int query(int ql, int qr) { return query(1, n, 1, ql, qr); }
};
void Solve(){
  int n; cin>>n; vector<int> a(n); for(auto& x : a)cin>> x;
  vector<int> sorted_a(a.begin(), a.end());
  sort(sorted_a.begin(),sorted_a.end());
  map<int,int> coord;
  int at =1;
  for(int i = 0;i<n; i++){
    if(!coord.count(sorted_a[i]))coord[sorted_a[i]] = at++;
  }

  SegTree sgt(coord.size()+1);

  sgt.update(coord[a[0]], coord[a[0]],  1);

  for(int i =1; i <n; i++){
    int mxprev= sgt.query(1, coord[a[i]]-1);
    if(mxprev != SegTree::NEUTRAL){
      sgt.update(coord[a[i]], coord[a[i]], mxprev+1);
    }else{
      sgt.update(coord[a[i]], coord[a[i]], 1);
    }
  }

  cout << sgt.query(1, coord.size()) <<endl;
  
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