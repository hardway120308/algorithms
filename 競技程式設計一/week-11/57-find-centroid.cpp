#include <bits/stdc++.h>
#define vi vector<int>
#define vvi vector<vector<int>>
using namespace std;
int N, ans = 1;
// sz[u]表示以u爲根的子樹大小（u included）
vi sz;
// leave node的subtree大小是1
void dfs(vvi& tree, int node, int parent = -1) {
    int max_children_size = 0;
    sz[node] = 1;
    // 往子節點的子樹
    for (auto child : tree[node]) {
        if (child == parent)
            continue;
        dfs(tree, child, node);
        sz[node] += sz[child];
        max_children_size = max(max_children_size, sz[child]);
    }

    // 往父節點的子樹
    max_children_size = max(max_children_size, N - sz[node]);

    if (max_children_size <= N / 2) {
        ans = node;
    }
}

signed main() {
    cin >> N;
    vvi tree;
    tree.assign(N + 1, vector<int>(0));
    sz.assign(N + 1, 0);
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        cin >> u >> v;
        tree[u].emplace_back(v);
        tree[v].emplace_back(u);
    }

    dfs(tree, 1);
    cout << ans << '\n';
}
