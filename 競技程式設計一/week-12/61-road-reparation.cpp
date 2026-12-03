#include <bits/stdc++.h>
#define int long long
#define tiii tuple<int, int, int>
using namespace std;

// DSU
struct DSU {
    vector<int> p, sz;

    DSU(int n) {
        p.resize(n + 1);
        sz.assign(n + 1, 1);
        iota(p.begin(), p.end(), 0);
    }

    int find(int x) {
        if (p[x] == x)
            return x;
        // 路徑壓縮
        return p[x] = find(p[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b)
            return;

        // Union by size
        if (sz[a] < sz[b])
            swap(a, b);

        p[b] = a;
        sz[a] += sz[b];
    }

    int components_count() {
        set<int> roots;
        for (int i = 1; i < p.size(); i++) {
            roots.insert(find(i));
        }
        return roots.size();
    }
};
signed main() {
    int n, m;
    cin >> n >> m;
    priority_queue<tiii, vector<tiii>, greater<tiii>> edges;
    DSU dsu(n);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        edges.push({w, u, v});
    }

    int minCost = 0;
    while (not edges.empty()) {
        auto [w, u, v] = edges.top();
        edges.pop();

        // form a cycle
        if (dsu.find(u) == dsu.find(v)) {
            continue;
        } else {
            minCost += w;
            dsu.unite(u, v);
        }
    }

    int components_count = dsu.components_count();
    if (components_count == 1) {
        cout << minCost << '\n';
    } else {
        cout << "IMPOSSIBLE\n";
    }
}
