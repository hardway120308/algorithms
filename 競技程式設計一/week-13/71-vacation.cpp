#include <algorithm>
#include <bits/stdc++.h>

using namespace std;

signed main() {
    int n;
    cin >> n;
    vector<vector<int>> happiness(n, vector<int>(3, 0));
    for (int i = 0; i < n; i++) {
        for (int activity = 0; activity < 3; activity++) {
            int x;
            cin >> x;
            happiness[i][activity] = x;
        }
    }

    // dp[i][j] denotes the maximum happiness Taro can get within i days and the i-1 day choose activity j
    vector<vector<int>> dp(n + 1, vector<int>(3, 0));
    dp[0][0] = 0;
    dp[0][1] = 0;
    dp[0][2] = 0;
    for (int days = 1; days <= n; days++) {
        // comes from dp[days-1][0], dp[days-1][1], dp[days-1][2]
        for (int activity = 0; activity < 3; activity++) {
            vector<int> comes_from;
            for (int possible_previous_activity = 0; possible_previous_activity < 3; possible_previous_activity++) {
                if (possible_previous_activity == activity)
                    continue;
                comes_from.emplace_back(dp[days - 1][possible_previous_activity] + happiness[days - 1][activity]);
            }
            int best_choice = *max_element(comes_from.begin(), comes_from.end());
            dp[days][activity] = max(dp[days][activity], best_choice);
        }
    }

    cout << max({dp[n][0], dp[n][1], dp[n][2]}) << '\n';
}
