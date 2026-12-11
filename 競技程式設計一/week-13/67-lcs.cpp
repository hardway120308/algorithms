#include <algorithm>
#include <bits/stdc++.h>

using namespace std;

signed main() {
    string s;
    string t;
    cin >> s >> t;
    int n = s.size();
    int m = t.size();
    // dp[i][j]表示s用前i個char，t用前j個char的LCS長度
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    // DP
    dp[0][0] = 0;
    dp[0][1] = 0;
    dp[1][0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                // 以i-1結尾的
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    // Construct LCS
    int i = n;
    int j = m;
    string ans = "";
    while (i > 0 and j > 0) {
        if (s[i - 1] == t[j - 1]) {
            ans += s[i - 1];
            i--;
            j--;
        } else {
            // LCS的下一個字離i比較近
            if (dp[i - 1][j] > dp[i][j - 1]) {
                i--;
            } else {
                j--;
            }
        }
    }
    reverse(ans.begin(), ans.end());
    cout << ans << '\n';
}
