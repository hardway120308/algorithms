#include <bits/stdc++.h>
using namespace std;

// DSU保存聯通圖的各個Componenent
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
};

// 從沒有任何邊開始，每次開始加入邊，檢查首次聯通的時刻
signed main() {
    int N, M, Q;
    cin >> N >> M >> Q;

    vector<int> u(M + 1), v(M + 1);
    for (int i = 1; i <= M; i++) {
        cin >> u[i] >> v[i];
    }

    // 被刪除的邊編號
    vector<int> e(Q + 1);
    vector<bool> removed(M + 1, false);
    for (int j = 1; j <= Q; j++) {
        cin >> e[j];
        removed[e[j]] = true;
    }

    DSU dsu(N);

    // 先加入所有未被刪除的邊
    for (int i = 1; i <= M; i++) {
        if (!removed[i]) {
            dsu.unite(u[i], v[i]);
        }
    }

    // Q 週後仍然連通
    if (dsu.find(1) == dsu.find(N)) {
        cout << -1 << '\n';
        return 0;
    }

    // 倒序加邊
    for (int j = Q; j >= 1; j--) {
        // 加入這條邊
        dsu.unite(u[e[j]], v[e[j]]);
        // 可以聯通了
        if (dsu.find(1) == dsu.find(N)) {
            cout << j << '\n';
            return 0;
        }
    }

    // 全部邊都在的情況下依然不連通
    cout << 0 << '\n';
    return 0;
}
