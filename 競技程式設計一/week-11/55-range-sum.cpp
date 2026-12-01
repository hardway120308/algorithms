#include <bits/stdc++.h>

using namespace std;

const int MAXN = 2 * 1e5 + 1;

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
};
signed main() {
    // 建立前綴和S0=0，Sn=a1+a2+...+an
    // 則一個Information給我們S_l-S_r-1的訊息，知道其中一個就能找到另外一個，所以可以建立一個DSU，保存能被遞推出來
    // 要知道能不能得知全部的和，則知道Sn-S0即可，判斷N和0在不在同一個DSU裏面即可
    int N, Q;
    cin >> N >> Q;
    DSU dsu(MAXN);
    for (int i = 0; i < Q; i++) {
        int l, r;
        cin >> l >> r;
        dsu.unite(r, l - 1);
    }

    if (dsu.find(0) == dsu.find(N)) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
}
