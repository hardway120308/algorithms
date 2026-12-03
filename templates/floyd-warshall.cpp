#include <bits/stdc++.h>
#define G vector<vector<int>>
#define vvi vector<vector<int>>
#define int long long

using namespace std;
const int INF = 1e9;

vvi floyd_warshall(G& graph) {
    vvi dist = graph;
    for (int i = 0; i < graph.size(); i++) {
        dist[i][i] = 0;
    }
    for (int k = 0; k < graph.size(); k++) {
        for (int i = 0; i < graph.size(); i++) {
            for (int j = 0; j < graph.size(); j++) {
                if (dist[i][k] != INF and dist[k][j] != INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
    return dist;
}
signed main() {
    int N, M;
    cin >> N >> M;
    G graph(N, vector<int>(N, INF));

    for (int i = 0; i < M; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u][v] = w;
        graph[v][u] = w;
    }

    vvi dist = floyd_warshall(graph);

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << dist[i][j] << ' ';
        }
        cout << '\n';
    }
}
