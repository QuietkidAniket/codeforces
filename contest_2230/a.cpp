/**
 *    author: Anicetus_7
 *    created: 2026-05-18 20:05:36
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

void Solve(){
  int n,a,b,c; cin>>n>>a>>b;

  cout << min({ n*a, (n/3)* b +  (n%3)*a, (n/3)*b + b }) <<endl;
  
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


/**
 *    author: Anicetus_7
 *    created: 2026-05-24 09:05:46
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(20005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

class Sqrt_decomposition {
private:
    int n;
    vector<int> a; 
    vector<unordered_map<int, int>> mp; // stores frequencies in each block
    vector<int> lazy; // stores pending range additions for each block
    int block_size; 
    int s; 

    // Helper to apply pending lazy additions to actual elements in a block
    void push_down(int b) {
        if (lazy[b] == 0) return;
        int start = b * block_size;
        int end = min(n, (b + 1) * block_size);
        for (int i = start; i < end; ++i) {
            a[i] += lazy[b];
        }
        lazy[b] = 0;
    }

    // Helper to rebuild the frequency map for a specific block
    void build_block(int b) {
        mp[b].clear();
        int start = b * block_size;
        int end = min(n, (b + 1) * block_size);
        for (int i = start; i < end; ++i) {
            mp[b][a[i]]++;
        }
    }

public:
    void init(const vector<int>& arr) {
        this->n = arr.size();
        this->a = arr;
        this->block_size = max(1ll, (int)sqrt(n));
        this->s = (n + block_size - 1) / block_size;
        mp.resize(s);
        lazy.assign(s, 0);
        build();
    }

    void build() {
        for (int i = 0; i < n; i++) {
            int blk_id = i / block_size;
            mp[blk_id][a[i]]++;
        }
    }

    void update(int l, int r, int val) {
        int left_block = l / block_size;
        int right_block = r / block_size;

        // l, r within a single block
        if (left_block == right_block) {
            push_down(left_block);
            for (int i = l; i <= r; ++i) a[i] += val;
            build_block(left_block);
            return;
        }

        // left partial block
        push_down(left_block);
        int left_end = (left_block + 1) * block_size - 1;
        for (int i = l; i <= left_end; ++i) a[i] += val;
        build_block(left_block);

        // full blocks
        for (int b = left_block + 1; b <= right_block - 1; ++b) {
            lazy[b] += val;
        }

        // right partial block
        push_down(right_block);
        int right_start = right_block * block_size;
        for (int i = right_start; i <= r; ++i) a[i] += val;
        build_block(right_block);
    }

    int query(const vector<int>& nums1, int tot) {
        int cnt = 0;
        for (int x : nums1) {
            int req = tot - x;
            for (int b = 0; b < s; ++b) {
                int target = req - lazy[b];
                if (mp[b].count(target)) {
                    cnt += mp[b][target];
                }
            }
        }
        return cnt;
    }
};

void Solve(){
    int n, m, q;
    cin >> n >> m >> q;
    
    vector<int> nums1(n);
    for(int i = 0; i < n; i++) cin >> nums1[i];
    
    vector<int> nums2(m);
    for(int i = 0; i < m; i++) cin >> nums2[i];
    
    
    Sqrt_decomposition sqd;
    sqd.init(nums2);
    
    for(int i = 0; i < q; i++) {
        int type;
        cin >> type;
        if(type == 1) {
            int l, r, val;
            cin >> l >> r >> val;
            sqd.update(l, r, val);
        } else {
            int tot;
            cin >> tot;
            cout << sqd.query(nums1, tot) << " ";
        }
    }
    cout << "\n";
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