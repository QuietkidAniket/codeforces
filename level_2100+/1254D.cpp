/**
 *    author: Anicetus_7
 *    created: 2026-10-01 10:28:19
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
#define MOD (int)(998244353)
#define MAX (int)(150005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());


// Tree characteristics
int n = 0;
int sz[MAX];
int depth[MAX];
vector<int> adj[MAX];

// heavy light decomposition
int heavy[MAX];
int chain_head[MAX];
int parent[MAX];
// int pos[MAX];
// int inv[MAX];
int lazy[MAX];

// euler tour
// int euler[MAX];
int tin[MAX];
int tout[MAX];
int timer = 1;

// fenwick tree
int pref[MAX];

/** Euler Tour + HLD heavy edge allocation */
void dfs(int node, int par){
  sz[node] = 1;
  parent[node]= par;
  tin[node] = timer++;
  
  heavy[node] = -1;
  chain_head[node] = node;
  int mx = 0, mxid= -1;
  
  for(int ad : adj[node]){
    if(ad == par)continue;
    depth[ad] = depth[node] + 1;
    dfs(ad, node);
    sz[node] += sz[ad];
    if(mx < sz[ad]){
      mx = sz[ad];
      mxid=  ad;
    }
  }

  heavy[node] = mxid;
  tout[node] = timer;
}

/** HLD */ 
void dfs_hld(int nd, int par){

  if(heavy[nd] != -1){
    chain_head[heavy[nd]] = chain_head[nd];
    dfs_hld(heavy[nd], nd);
  }

  for(int ad: adj[nd]){
    if(ad== par || ad == heavy[nd])continue;
    dfs_hld(ad, nd);
  }
}

void update_fenwick(int node, int val){
  for(int idx = node; idx <= n; idx+= (idx&(-idx))){
    pref[idx] += val;
    pref[idx] %= MOD;
  }
}
void update_fenwick(int node1, int node2, int val){
  update_fenwick(node1, val);
  update_fenwick(node2+1, (MOD-val)%MOD);
}

int query_fenwick(int node){
  int sum =0;
  for(int idx = node; idx >0; idx-= (idx &(-idx))){
    sum += pref[idx];
    sum %= MOD;
  }
  return sum%MOD;
}
int query_fenwick(int node1, int node2){
  return (query_fenwick(node2) - query_fenwick(node1-1))%MOD;
}

int total = 0;
int mod_pow(int base, int exp){
  int res= 1;
  while(exp > 0){
    if(exp&1)res = res * base %MOD;
    base = base* base %MOD;
    exp >>= 1;
  }
  return res %MOD;
}

int mod_inv(int num){
  return mod_pow(num, MOD- 2);
}
/**
 * the whole upper component of v is incremented by d with probability sz[v]/n
 * and only when r lies in lower component
 * 
 * for a child c of v, the subtree c is incremented by d with probability (n-sz[c])/n
 * if only when r is not in the subtree of c.
 */

void update(int v, int d){
  int val = (d* sz[v] %MOD) * mod_inv(n) %MOD;
  total += val;
  total %= MOD;

  // avoid updating the subtree of v
  update_fenwick(tin[v], tout[v]-1, (MOD-val)%MOD);

  // we have a expectation increment of d for v;
  update_fenwick(tin[v], tin[v], d);

  // increment the lazy tag to v
  lazy[v] += d;
  lazy[v] %=  MOD;

  // update the heavy child
  if(heavy[v] != -1){
    update_fenwick(tin[heavy[v]], tout[heavy[v]]-1, (d*(n-sz[heavy[v]]) %MOD) *mod_inv(n)%MOD);
  }
}

int query(int v){
  int ans =  (total+ query_fenwick(tin[v]))%MOD;
  int cur = v;
  while(chain_head[cur] != 1){
    // heavy child
    int c = chain_head[cur];
    // parent of the heavy child
    int p = parent[c];

    // we take the lazy tag of the parent of the heavy child
    ans += (lazy[p]  * (n-sz[c]) %MOD) * mod_inv(n) %MOD;
    ans %= MOD;

    cur = p;
  }
  return ans;
}


void Solve(){
  int q; cin>>n>>q;

  for(int i= 0; i <n-1; i++){
    int u,v ;cin>>u>>v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  dfs(1,0);
  dfs_hld(1,0);

  for(int i =0;i < q; i++){
    int c; cin>>c;
    if(c==1){
      int v, d; cin>>v>>d;
      update(v,d);
    }else{
      int v; cin>>v;
      cout << query(v) << "\n";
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