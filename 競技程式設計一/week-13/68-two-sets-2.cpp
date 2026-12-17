#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 1e9 + 7;

signed main() {
    int n;
    cin >> n;

    int total = n * (n + 1) / 2;
    if (total % 2 != 0) {
        cout << 0 << '\n';
        return 0;
    }

    int target = total / 2;
    // dp[i]表示以目前考慮的數字範圍湊出和爲i的子集合的方法數
    vector<int> dp(target + 1, 0);
    dp[0] = 1; // 什麼都不選，總和為 0 的方法數為 1

    // 讓 n 這個數字必須在第二個集合中
    for (int i = 1; i <= n - 1; i++) {
        // 0/1背包空間壓縮，必須倒序更新
        // // 用 1..i 湊出總和 j 的方法數 = (用 1..i-1 湊出 j 的方法數) + (用 1..i-1 湊出 j-i 的方法數)
        // dp[coins][amt] = dp[coins-1][amt] + dp[coins-1][amt-coin] (for all coin)
        for (int j = target; j >= i; j--) {
            dp[j] = (dp[j] + dp[j - i]) % MOD;
        }
    }

    cout << dp[target] << '\n';
}
