#include "bits/stdc++.h"
#define int long long
// cost, bitmask, side
#define State tuple<int, int, int>
using namespace std;
int N;
const int INF = 1e18;

signed main() {
    cin >> N;
    vector<vector<int>> graph(N, vector<int>(N, 0));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> graph[i][j];
        }
    }

    int FULL = (1 << N) - 1;
    // 轉換成一張圖（bitmask, side）
    // bitmask是在起點的人的mask
    // side = 0 代表手電筒沒過河
    // side = 1 代表手電筒過河
    // 邊的權重爲相互轉移的成本
    // 求從(FULL, 0)轉移到(0,1)的最短路徑
    vector<vector<int>> dist(1 << N, vector<int>(2, INF));
    // 起點
    dist[FULL][0] = 0;

    priority_queue<State, vector<State>, greater<State>> PQ;

    PQ.emplace(0, FULL, 0);

    while (not PQ.empty()) {
        auto [cost, bitmask, side] = PQ.top();
        PQ.pop();

        if (cost > dist[bitmask][side])
            continue;

        // 根據手電筒決定available
        int available = 0;
        if (side == 0) {
            available = bitmask;
        } else {
            // FULL 扣去bitmask 爲在河對岸的人
            available = FULL ^ bitmask;
        }
        int next_side = side ^ 1;

        // 枚舉讓i自己過 或 讓i,j一起過
        for (int i = 0; i < N; i++) {
            if (not(available & (1 << i)))
                continue;
            // 讓i自己過，用xor移到另外一側
            int new_mask_1 = bitmask ^ (1 << i);
            int new_cost_1 = cost + graph[i][i];
            if (new_cost_1 < dist[new_mask_1][next_side]) {
                dist[new_mask_1][next_side] = new_cost_1;
                PQ.emplace(new_cost_1, new_mask_1, next_side);
            }

            for (int j = i + 1; j < N; j++) {
                if (not(available & (1 << j)))
                    continue;
                int new_mask_2 = bitmask ^ (1 << i) ^ (1 << j);
                int new_cost_2 = cost + graph[i][j];
                if (new_cost_2 < dist[new_mask_2][next_side]) {
                    dist[new_mask_2][next_side] = new_cost_2;
                    PQ.emplace(new_cost_2, new_mask_2, next_side);
                }
            }
        }
    }

    cout << dist[0][1] << '\n';
}
