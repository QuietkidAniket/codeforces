  /**
   *    author: Anicetus_7
   *    created: 2026-09-09 16:02:06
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
  #define MOD (int)(1e9 + 9)
  #define MAX (int)(300005)
  mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

  int f[MAX];

  void generate(){
    f[0] = 0;
    f[1] = f[2]  =1;
    for(int i =3;i < MAX; i++){
      (f[i] = f[i-1] +  f[i-2] ) %= MOD;
    }
  }

  struct node{
    int a1 = 0;
    int a2 = 0;
    node() = default;
    node(int a,int b):  a1(a), a2(b) {}
    node operator+(const node& other){
      node temp(a1, a2);
      temp.a1 += other.a1;
      temp.a2 += other.a2;
      return temp;
    }
  };

  struct segtree{
    vector<int> seg;
    vector<node> lazy;
    int n;
    segtree(int n_): n(n_){
      seg.resize(4*n+5);
      lazy.resize(4*n+5);
    }
    void push(int l, int r, int pos){
      if(!lazy[pos].a1 && !lazy[pos].a2)return;

      int len = r-l+1;
      (seg[pos] += f[len]*lazy[pos].a1 + (f[len+1] - 1)*lazy[pos].a2) %= MOD;
      if(l != r){
        int mid = (l+r)>>1;
        (lazy[pos*2].a1 += lazy[pos].a1) %= MOD;
        (lazy[pos*2].a2 += lazy[pos].a2) %= MOD;
        (lazy[pos*2 +1].a1 += f[mid-l] * lazy[pos].a1 +  f[mid-l+1]*lazy[pos].a2) %= MOD;
        (lazy[pos*2 +1].a2 += f[mid-l+1] * lazy[pos].a1 +  f[mid-l+2]*lazy[pos].a2) %= MOD;
      }
      lazy[pos].a1 = lazy[pos].a2= 0;
    }
    void build(vector<int>& a, int l, int r, int pos){
      if(l == r){
        seg[pos] = a[l];
        return;
      }

      int mid = (l+r) >> 1;
      build(a, l, mid, pos*2);
      build(a, mid+1, r, pos*2+1);
      (seg[pos] = seg[pos*2] + seg[pos*2+1]) %= MOD;
    }
    void update(int ql, int qr, int l, int r, int pos){
      push(l,r,pos);
      if(l > qr || ql > r)return;
      if(ql <= l && r <= qr){
        (lazy[pos].a1 += f[l-ql +1]) %= MOD;
        (lazy[pos].a2 += f[l-ql +2]) %= MOD;
        push(l,r,pos);
        return;
      }
      int mid = (l+r) >> 1;
      update(ql, qr, l, mid, pos*2);
      update(ql, qr, mid+1, r, pos*2+1);
      (seg[pos] = seg[pos*2] + seg[pos*2+1]) %= MOD;
    }
    int query(int ql, int qr, int l, int r, int pos){
      push(l,r ,pos);
      if(l > qr || ql > r)return 0;
      if(ql <= l && r<= qr){
        return seg[pos];
      }
      int mid =(l+r)>>1;
      return (query(ql, qr, l, mid, pos*2) + query(ql, qr, mid+1, r, pos*2+1))%MOD;
    }
  };


  void Solve(){
    int n, m; cin>>n>>m;
    vector<int> a(n+1); for(int i =1; i<=n; i++)cin>>a[i];

    segtree sgt(n+1);
    sgt.build(a,1,n,1);

    for(int i =0; i<m; i++){
      int c; cin>>c;
      if(c == 1){
        int ql,qr; cin>>ql>>qr;
        sgt.update(ql, qr, 1, n, 1);
      }else{
        int ql,qr; cin>>ql>>qr;
        cout << sgt.query(ql, qr, 1, n, 1) << "\n";
      }
    }
    
  }

  //|------------------------------------------[MAIN]------------------------------------------|
  int32_t main(){
    auto begin = std::chrono::high_resolution_clock::now();
    ios::sync_with_stdio(0); cin.tie(0);
    int t = 1;
    // cin>> t;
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