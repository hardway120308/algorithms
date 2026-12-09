// 用Adj list
#include <bits/stdc++.h>

using namespace std;

pair<bool, vector<int>> kahn_algorithm(vector<vector<int>>& graph, vector<int>& in_degree) {
    bool is_dag = false;
    vector<int> ans;

    queue<int> Q;

    // 加入in_degree = 0 的 node作爲start state
    for (int i = 0; i < graph.size(); i++) {
        if (in_degree[i] == 0)
            Q.emplace(i);
    }

    while (not Q.empty()) {
        auto u = Q.front();
        Q.pop();
        ans.emplace_back(u);
        for (auto v : graph[u]) {
            // u->v
            in_degree[v]--;
            if (in_degree[v] == 0)
                Q.emplace(v);
        }
    }

    is_dag = ans.size() == graph.size();

    return {is_dag, ans};
}

signed main() {
    // 判斷是否DAG+Topological Sorting
    int n, m;
    cin >> n >> m;
    vector<vector<int>> graph(n, vector<int>(0));
    vector<int> in_degree(n, 0);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        // u -> v
        graph[u].emplace_back(v);
        in_degree[v]++;
    }

    auto [is_dag, sorted] = kahn_algorithm(graph, in_degree);
    if (is_dag) {
        for (auto item : sorted) {
            cout << item + 1 << ' ';
        }
        cout << '\n';
    } else {
        cout << "IMPOSSIBLE\n";
    }
}
