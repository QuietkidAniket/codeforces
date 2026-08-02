/**
 *    author: Anicetus_7
**/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF (int)1e18
#define MOD (int)(1e9 + 7)
#define MAX (int)(200005)
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

void Solve(){
	int n, k, v; cin>>n>>k>>v;
	vector<vector<int>> adj(n+1);
	for(int i =0 ;i  <n-1; i++){
	    int u, w; cin>>u>>w;
	    adj[u].push_back(w);
	    adj[w].push_back(u);
	}
   	function<int(int, int)> dfs = [&](int node, int par)->int{
        if(adj[node].size() ==1)return 1;
        int mn1= INF, mn2 = INF;
        for(int adjnode: adj[node]){
            if(adjnode != par){
                int res = dfs(adjnode, node);
                if(mn1 > res){
                    mn2 = mn1;
                    mn1 = res;
                }else mn2 = min(mn2, res);
            }
        }
        if(mn1 + mn2 <= k+1)return 1;
        return mn1+ 1;
    };
	if(dfs(v,0)==1)cout << "YES\n";
	else cout <<"NO\n";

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
