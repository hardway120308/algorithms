#include <bits/stdc++.h>
#define int long long

using namespace std;

signed main() {
    int n;
    cin >> n;

    vector<int> a(n);
    int sum = 0;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
    }

    // 區間[l,r]能獲得的最大分數差（first-second）
    vector<vector<int>> dp(n, vector<int>(n, 0));

    // Base Case: 區間長度爲1
    for (int i = 0; i < n; i++) {
        dp[i][i] = a[i];
    }

    // 必須先枚舉區間長度再枚舉L
    // 因爲區間長度大的dp取決於區間長度小的人的dp答案
    for (int len = 2; len <= n; len++) {
        for (int l = 0; l + len <= n; l++) {
            int r = l + len - 1;

            // 兩種選擇：
            // 拿走最前面的數字，由dp[l+1][r]轉移過來，而且輪到對手操作，所以扣掉分數差（對手走最優解）
            // 拿走最後面的數字，由dp[l][r-1]轉移過來，而且輪到對手操作，所以扣掉分數差（對手走最優解）
            dp[l][r] = max(a[l] - dp[l + 1][r], a[r] - dp[l][r - 1]);
        }
    }

    // First+Second=分數和
    // First-Second=dp[0][n-1]
    cout << (sum + dp[0][n - 1]) / 2 << '\n';

    return 0;
}
