#include <bits/stdc++.h>
#define int long long
using namespace std;

vector<int> color;

bool dfs(vector<vector<int>>& graph, int u, int c) {
    if (color[u])
        return (color[u] == c);
    color[u] = c;

    for (auto v : graph[u]) {
        if (not dfs(graph, v, c * -1)) {
            return false;
        }
    }
    return true;
}

signed main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> graph(n, vector<int>(0));

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        graph[u].emplace_back(v);
        graph[v].emplace_back(u);
    }
    color.assign(n, 0);
    bool ans = true;
    // 對每一個component塗色
    for (int i = 0; i < n; i++) {
        if (not color[i] and not dfs(graph, i, 1)) {
            ans = false;
        }
    }

    if (ans) {
        for (int i = 0; i < n; i++) {
            char text = (color[i] == 1) ? '1' : '2';
            cout << text << ' ';
        }
    } else {
        cout << "MANY";
    }

    cout << '\n';
}
