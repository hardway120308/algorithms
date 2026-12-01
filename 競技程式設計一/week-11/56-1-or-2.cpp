#include <bits/stdc++.h>

using namespace std;

const int MAXN = 2 * 1e5 + 1;

// DSU
struct DSU {
    vector<int> p, sz;
    set<int> roots;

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
// 把所有互相決定的node化成圖，答案是component的數量
signed main() {
    int N, M;
    vector<vector<int>> tree;
    cin >> N >> M;
    DSU dsu(N);
    for (int i = 0; i < M; i++) {
        int x, y, z;
        cin >> x >> y >> z;
        if (z % 2 == 1) {
            // 1 2 or 2 1 x->y 有一個邊
            dsu.unite(x, y);
        } else {
            // 2 2 or 1 1 x->y 有一個邊
            dsu.unite(x, y);
        }
    }
    cout << dsu.components_count() << '\n';
}
