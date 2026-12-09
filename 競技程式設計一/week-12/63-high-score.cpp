#include <bits/stdc++.h>
#define int long long
using namespace std;

const int INF = 1e15;
// u->v
struct Edge {
    int u, v;
    int cost;
};

// 必須把Edge反轉
vector<bool> fill_can_reach_last_node(vector<vector<int>>& graph, int n) {
    vector<bool> res(n, false);
    res[n - 1] = true;
    queue<int> Q;
    Q.push(n - 1);
    while (not Q.empty()) {
        auto u = Q.front();
        Q.pop();

        // Actually v->u
        for (auto v : graph[u]) {
            if (not res[v]) {
                res[v] = true;
                Q.push(v);
            }
        }
    }
    return res;
}

// 類似Dijkstra的更新path
bool relax(vector<int>& d, Edge& e) {
    if (d[e.u] == INF) {
        return false;
    }
    // 到v的成本大於先走到u再走edge的成本
    if (d[e.v] > d[e.u] + e.cost) {
        d[e.v] = d[e.u] + e.cost;
        return true; // has updated
    }
    return false; // no updated
}

// 窮舉所有edges，做到不能鬆弛
// O(V*E)
vector<int> bellman_ford(vector<Edge> edges, vector<bool> can_reach_last_node, int n, int start = 0) {
    vector<int> dist(n, INF);

    dist[start] = 0;

    // 最多跑V輪（V節點數）
    for (int t = 0; t < n; t++) {
        // while (true) {
        bool update = false;
        bool cycle_to_end = false;

        for (auto& e : edges) {
            auto res = relax(dist, e);
            update |= res;
            if (res and can_reach_last_node[e.v]) {
                cycle_to_end = true;
            }
        }

        // 跑了N輪還更新，有負環
        if (t == n - 1 and cycle_to_end)
            // 1 to n-1 路上有負環
            return {};
    }
    return dist;
}

signed main() {
    int n, m;
    cin >> n >> m;
    vector<Edge> edges;
    vector<vector<int>> rev_graph(n, vector<int>(0));
    for (int i = 0; i < m; i++) {
        int u, v, cost;
        cin >> u >> v >> cost;
        u--;
        v--;
        Edge e = {u, v, -cost};
        rev_graph[v].emplace_back(u);
        edges.emplace_back(e);
    }
    auto can_reach_last_node = fill_can_reach_last_node(rev_graph, n);
    auto dist = bellman_ford(edges, can_reach_last_node, n);
    if (dist.size() > 0) {
        cout << -dist[n - 1] << '\n';
    } else {
        cout << -1 << '\n';
    }
}
