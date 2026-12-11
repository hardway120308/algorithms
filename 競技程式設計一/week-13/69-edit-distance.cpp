#include <bits/stdc++.h>

using namespace std;

signed main() {
    string s, t;
    cin >> s >> t;
    int n = s.size();
    int m = t.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    // 初始狀態，當i=0或j=0時，需要刪除一個字串的所有字元
    for (int i = 0; i <= n; i++) {
        dp[i][0] = i;
    }
    for (int j = 0; j <= m; j++) {
        dp[0][j] = j;
    }

    // 讓s變成t
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            // no need to edit
            if (s[i - 1] == t[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                // add
                // replace
                // remove
                dp[i][j] = min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]}) + 1;
            }
        }
    }
    cout << dp[n][m] << '\n';
}
