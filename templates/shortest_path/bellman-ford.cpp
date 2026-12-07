#include <bits/stdc++.h>
// Support 負權無環圖
using namespace std;

const int INF = 1e9;
// u->v
struct Edge {
    int u, v;
    int cost;
};

// 類似Dijkstra的更新path
bool relax(vector<int>& d, Edge& e) {
    // 到v的成本大於先走到u再走edge的成本
    if (d[e.v] > d[e.u] + e.cost) {
        d[e.v] = d[e.u] + e.cost;
        return true; // has updated
    }
    return false; // no updated
}

// 窮舉所有edges，做到不能鬆弛
// O(V*E)
vector<int> bellman_ford(vector<Edge> edges, int n, int start = 0) {
    vector<int> dist(n, INF);

    dist[start] = 0;

    // 最多跑V輪（V節點數）
    for (int t = 0; t < n; t++) {
        // while (true) {
        bool update = false;

        for (auto& e : edges) {
            update |= relax(dist, e);
        }

        // 跑了N輪還更新，有負環
        if (t == n and update)
            return {};
    }
    return dist;
}

signed main() {
    int n, m;
    cin >> n >> m;
    vector<Edge> edges;
    for (int i = 0; i < m; i++) {
        int u, v, cost;
        cin >> u >> v >> cost;
        Edge e = {u, v, cost};
        edges.emplace_back(e);
    }
}
