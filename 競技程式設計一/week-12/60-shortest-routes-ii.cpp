#include <bits/stdc++.h>
#define int long long
#define vvi vector<vector<int>>
using namespace std;
const int INF = 1e14;

signed main() {
    int n, m, q;
    cin >> n >> m >> q;
    vvi graph(n, vector<int>(n, INF));

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        u--;
        v--;
        graph[u][v] = min(graph[u][v], w);
        graph[v][u] = min(graph[v][u], w);
    }

    for (int i = 0; i < n; i++) {
        graph[i][i] = 0;
    }

    // floyd-warhsall

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (graph[i][k] != INF and graph[k][j] != INF) {
                    graph[i][j] = min(graph[i][j], graph[i][k] + graph[k][j]);
                }
            }
        }
    }

    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        if (graph[a][b] != INF) {
            cout << graph[a][b] << '\n';
        } else {
            cout << -1 << '\n';
        }
    }
}
