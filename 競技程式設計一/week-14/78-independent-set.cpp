#include "bits/stdc++.h"
#define int long long
using namespace std;

const int MOD = 1e9 + 7;

// dp[u][0] 表示不選u的狀況下，以u爲根的子樹的最大獨立集的節點數
// dp[u][1] 表示選u的狀況下，以u爲根的子樹的最大獨立集的節點數
vector<vector<int>> dp;
vector<vector<int>> graph;
// ways[u][0] 表示不選u的狀況下，以u爲根的子樹的獨立集的方案數
// ways[u][1] 表示選u的狀況下，以u爲根的子樹的獨立集的方案數
vector<vector<int>> ways;

void dfs(int u, int parent = -1) {
    dp[u][0] = 0;
    dp[u][1] = 1;
    ways[u][0] = 1;
    ways[u][1] = 1;
    for (auto v : graph[u]) {
        if (parent == v)
            continue;
        dfs(v, u);
        dp[u][0] += max(dp[v][0], dp[v][1]);
        dp[u][1] += dp[v][0];

        ways[u][0] *= (ways[v][0] + ways[v][1]) % MOD;
        ways[u][0] %= MOD;
        ways[u][1] *= ways[v][0] % MOD;
        ways[u][1] %= MOD;
    }
}

signed main() {
    int N;
    cin >> N;
    graph.assign(N, vector<int>(0));
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        graph[u].emplace_back(v);
        graph[v].emplace_back(u);
    }

    dp.assign(N, vector<int>(2, 0));
    ways.assign(N, vector<int>(2, 0));
    // 狀態轉移：
    // dp[u][0] 不選u時，u的子節點v選或不選都可以 dp[u][0] = sigma all v max(dp[v][0],dp[v][1])
    // dp[u][1] 選u時 u的子節點都不能選 dp[u][1] = sigma dp[v][0] + 1
    dfs(0);
    cout << (ways[0][0] + ways[0][1]) % MOD << '\n';
}
