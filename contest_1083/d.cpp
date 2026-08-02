/**
 * author: Anicetus_7
 * created: 2026-03-20 10:59:39
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

struct SegTree {
    int n;
    vector<int> seg;
    vector<int> lazy;

    SegTree(int _n) {
        n = _n;
        seg.assign(4 * n + 5, 0);
        lazy.assign(4 * n + 5, 0);
    }

    void push(int l, int r, int pos) {
        if (lazy[pos] == 0) return;
        seg[pos] += lazy[pos] * (r - l + 1);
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
        seg[pos] = seg[pos * 2] + seg[pos * 2 + 1];
    }

    void update(int l, int r, int pos, int ql, int qr, int qval) {
        push(l, r, pos);
        if (ql > r || qr < l) return;
        if (ql <= l && qr >= r) {
            lazy[pos] += qval;
            push(l, r, pos);
            return;
        }
        int mid = (l + r) / 2;
        update(l, mid, pos * 2, ql, qr, qval);
        update(mid + 1, r, pos * 2 + 1, ql, qr, qval);
        seg[pos] = seg[pos * 2] + seg[pos * 2 + 1];
    }

    int query(int l, int r, int pos, int ql, int qr) {
        push(l, r, pos);
        if (ql > r || qr < l) return 0;
        if (ql <= l && qr >= r) return seg[pos];
        int mid = (l + r) / 2;
        return query(l, mid, pos * 2, ql, qr) + query(mid + 1, r, pos * 2 + 1, ql, qr);
    }

    void build(const vector<int>& a) { build(a, 1, n, 1); }
    void update(int ql, int qr, int val) { update(1, n, 1, ql, qr, val); }
    int query(int ql, int qr) { return query(1, n, 1, ql, qr); }
};


void Solve(){
    int n; cin >> n;
    vector<int> a(n); 
    for(auto& x : a) cin >> x; 
    
    map<int,int> mp;
    for(int i = 0 ; i < n; i++){
        mp[a[i]] = i;
    }
    set<int> st;
    SegTree sgt(n);
    
    int cnt = 0;
    for(auto it = mp.rbegin(); it != mp.rend(); ++it){
        int idx = it->second;
        
        // 1-based indexing for Segment Tree
        if(sgt.query(idx + 1, idx + 1) >= 1) continue;
        
        auto right = st.upper_bound(idx);
        
        // Assume bounds stretch to array edges initially
        int l = idx; 
        int r = n - 1 - idx; 
        
        if(right != st.end()){
            r = *right - idx - 1;
        }
        if(right != st.begin()){
            auto left = prev(right); // Safe to call now
            l = idx - *left - 1;
        }
        
        if(l <= r){
            if(l > 0){
                sgt.update(idx - l + 1, idx, 1);
            }
            cnt += l;
        } else {
            if(r > 0){
                sgt.update(idx + 2, idx + r + 1, 1);
            }
            cnt += r;
        }
        st.insert(idx);
    }
    cout << cnt << "\n";
}

//|------------------------------------------[MAIN]------------------------------------------|
int32_t main(){
  auto begin = std::chrono::high_resolution_clock::now();
  ios::sync_with_stdio(0); cin.tie(0);
  int t = 1;
  cin >> t;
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