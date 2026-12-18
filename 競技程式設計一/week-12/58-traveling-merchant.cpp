#include <bits/stdc++.h>
#define int long long
using namespace std;

using i128 = __int128_t;

const int INF = 4e18;

struct Edge {
    int u, v;
    int profit, cost;
};

signed main() {
    int N, M, K;
    cin >> N >> M >> K;

    // B[i][j], S[i][j] 表示在市場i買入/賣出物品j能獲得的利潤/需要的成本
    vector<vector<int>> B(N + 1, vector<int>(K + 1));
    vector<vector<int>> S(N + 1, vector<int>(K + 1));

    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= K; ++j) {
            cin >> B[i][j] >> S[i][j];
        }
    }

    // Floyd-Warshall
    vector<vector<int>> dist(N + 1, vector<int>(N + 1, INF));

    for (int i = 1; i <= N; ++i) {
        dist[i][i] = 0;
    }

    for (int i = 0; i < M; ++i) {
        int u, v, t;
        cin >> u >> v >> t;
        dist[u][v] = min(dist[u][v], t);
    }

    for (int k = 1; k <= N; ++k) {
        for (int i = 1; i <= N; ++i) {
            if (dist[i][k] == INF)
                continue;

            for (int j = 1; j <= N; ++j) {
                if (dist[k][j] == INF)
                    continue;

                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    // 枚舉所有市場u,v 找出它們買賣哪個物品獲得最多利潤
    // 建立交易圖
    // u -> v:
    // profit = 在 u 買入、在 v 賣出的最大利潤
    // cost = 從 u 移動到 v 的最短時間
    // 最後建立一個Edge

    vector<Edge> edges;

    for (int u = 1; u <= N; ++u) {
        for (int v = 1; v <= N; ++v) {
            if (u == v || dist[u][v] == INF)
                continue;

            int best_profit = 0;

            for (int j = 1; j <= K; ++j) {
                if (B[u][j] == -1 || S[v][j] == -1)
                    continue;

                best_profit = max(best_profit, S[v][j] - B[u][j]);
            }

            edges.push_back({u, v, best_profit, dist[u][v]});
        }
    }

    // 使用Bellman-Ford判斷是否存在效率 >= mid 的 profit cycle
    // 最大距離版本的Bellman-Ford
    auto can = [&](int mid) -> bool {
        vector<i128> dp(N + 1, 0);

        // 將非負環轉換成正權環
        // W' = (N+1) * (profit - mid * cost) + 1

        for (int iter = 1; iter <= N; ++iter) {
            bool updated = false;

            for (const auto& e : edges) {
                // mid * cost 達到efficiency所需利潤
                // 整段路徑必須滿足 profit - mid * cost >= 0
                // 定義W = profit - mid * cost
                // 爲了把 >= 轉換成 > ，我們要讓負權保持負權，正權保持正權，零權重（剛好efficiency）轉爲正權重
                i128 w = (i128)(N + 1) * ((i128)e.profit - (i128)mid * e.cost) + 1;

                // 鬆弛，取最大權重者
                if (dp[e.v] < dp[e.u] + w) {
                    dp[e.v] = dp[e.u] + w;
                    updated = true;
                }
            }

            if (!updated)
                return false;

            // 第 N 輪仍然有更新，代表存在正權環
            if (iter == N)
                return true;
        }

        return false;
    };

    // Binary Search
    int low = 0;
    int high = 1e9;
    int ans = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (can(mid)) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    cout << ans << '\n';
}
