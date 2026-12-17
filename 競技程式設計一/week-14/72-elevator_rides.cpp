
#include <bits/stdc++.h>
#define int long long
using namespace std;
const int INF = 1e9;
signed main() {
    int n, x;
    cin >> n >> x;

    vector<int> w(n);

    for (int i = 0; i < n; i++) {
        cin >> w[i];
    }

    // dp[bitmask] 表示 載bitmask集合的人的 [電梯數, 最後一個電梯的載重]
    vector<pair<int, int>> dp((1 << n), {INF, 0});

    // 載0個人也要一趟
    dp[0] = {1, 0};

    // 先迭代小集合，再轉移成大集合
    for (int mask = 0; mask < (1 << n); mask++) {
        auto [cnt, cur] = dp[mask];

        // 不同人
        for (int i = 0; i < n; i++) {
            // 已經載過
            if (mask & (1 << i)) {
                continue;
            }

            int new_mask = mask | (1 << i);
            pair<int, int> candidate;

            // 可以裝得下i
            if (cur + w[i] <= x) {
                candidate = {cnt, cur + w[i]};
            } else {
                // 另外開一個電梯
                candidate = {cnt + 1, w[i]};
            }

            dp[new_mask] = min(dp[new_mask], candidate);
        }
    }

    cout << dp[(1 << n) - 1].first << '\n';

    return 0;
}
