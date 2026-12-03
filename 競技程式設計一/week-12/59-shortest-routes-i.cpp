#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define g vector<map<int, int>>
using namespace std;
const int INF = 1e14;
signed main() {
    int N, M;
    cin >> N >> M;
    g graph(N + 1);
    for (int i = 0; i < M; i++) {
        int a, b, w;
        cin >> a >> b >> w;
        if (graph[a].count(b)) {
            w = min(graph[a][b], w);
            graph[a][b] = w;
        }
        graph[a].insert({b, w});
    }

    // dist, id, min heap
    priority_queue<pii, vector<pii>, greater<pii>> PQ;
    vector<int> dist(N + 1, INF);
    dist[1] = 0;

    PQ.emplace(0, 1);

    while (not PQ.empty()) {
        // 取得目前的路徑長最小者
        auto [w, u] = PQ.top();
        PQ.pop();
        if (w > dist[u])
            continue;
        for (auto [v, cost] : graph[u]) {
            if ((dist[u] + cost) < dist[v]) {
                dist[v] = dist[u] + cost;
                PQ.emplace(dist[v], v);
            }
        }
    }
    for (int i = 1; i <= N; i++) {
        cout << dist[i] << ' ';
    }
    cout << '\n';
}
