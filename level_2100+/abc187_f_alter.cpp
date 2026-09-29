#include <bits/stdc++.h>
using namespace std;
#define int long long
#define mod 1000000007
void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n, vector<int>(n, 0));
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    vector<pair<int, vector<vector<int>>>> dp(1 << n, {n, {}});
    dp[0] = {0, {}};
    for (int i = 0; i < n; i++) {
        dp[1 << i] = {1, {vector<int>({i})}};
    }

    for (int i = 1; i < (1 << n); i++) {
        for (int j = 0; j < n; j++) {
            if (i & (1 << j)) {
                int num = dp[i ^ (1 << j)].first;
                if (num >= dp[i].first) {
                    continue;
                }
                int fit = 0;
                for (int x = 0; x < dp[i ^ (1 << j)].second.size(); x++) {
                    vector<int> com = dp[i ^ (1 << j)].second[x];
                    int f = 1;
                    for (auto u : com) {
                        if (adj[u][j] == 0) {
                            f = 0;
                            break;
                        }
                    }
                    if (f) {
                        fit = 1;
                        dp[i].second = dp[i ^ (1 << j)].second;
                        dp[i].second[x].push_back(j);
                        dp[i].first = num;
                        break;
                    }
                }
                if (!fit) {
                    if (num + 1 < dp[i].first) {
                        dp[i].first = num + 1;
                        dp[i].second = dp[i ^ (1 << j)].second;
                        dp[i].second.push_back(vector<int>({j}));
                    }
                }
            }
        }
    }
    int ans = dp[(1<<n) - 1].first;
    cout << ans;
}
int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int test = 1;
    // cin>>test;
    while (test--) {
        solve();
    }
    return 0;
}