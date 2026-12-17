#include <bits/stdc++.h>
using namespace std;

const int MAXN = 50000;

pair<bool, vector<int>> kahn_algorithm(vector<vector<int>>& graph, vector<int>& in_degree) {
    vector<int> ans;
    queue<int> Q;

    for (int i = 0; i < graph.size(); i++) {
        if (in_degree[i] == 0)
            Q.emplace(i);
    }

    while (!Q.empty()) {
        int u = Q.front();
        Q.pop();

        ans.emplace_back(u);

        for (auto v : graph[u]) {
            in_degree[v]--;

            if (in_degree[v] == 0)
                Q.emplace(v);
        }
    }

    return {ans.size() == graph.size(), ans};
}

signed main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> graph(n);
    vector<int> in_degree(n, 0);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;

        graph[u].emplace_back(v);
        in_degree[v]++;
    }

    auto [is_dag, sorted] = kahn_algorithm(graph, in_degree);

    // dp[u] 表示從 u 可以到達哪些節點，如果能達到則該位置被標成1
    vector<bitset<MAXN>> dp(n);

    // 反向拓樸排序，DP需要從Bottom Case遞推向上
    reverse(sorted.begin(), sorted.end());

    for (auto u : sorted) {
        // 自己一定可以到達自己
        dp[u].set(u, true);

        // 如果有邊u->v，則v能到的節點u一定可以到達
        for (auto v : graph[u]) {
            // 進行OR取可以到達的節點集合
            dp[u] |= dp[v];
        }
    }

    for (int i = 0; i < n; i++) {
        // 計算1的數量
        cout << dp[i].count() << " ";
    }

    cout << '\n';
}
