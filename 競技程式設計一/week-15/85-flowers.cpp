#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
using namespace std;

const int MAXN = 2 * 1e5 + 1;
inline int lowbit(int x) { return x & -x; }

// BIT是1-indexed，所以更新時候也需要是1-indexed
// 全部操作都是1-indexed
/// 維護data的前綴和Sx
class BITMax {
    vector<int> bit;
    int n;

  public:
    BITMax(int n) {
        this->bit.assign(n + 1, -1e9);
        this->n = n;
    }
    // 將data[p] = val
    void update(int x, int val) {
        for (; x <= this->n; x += lowbit(x)) {
            bit[x] = max(bit[x], val);
        }
    }
    // 查詢前綴（1到x）的最大者
    int query(int x) {
        long long ans = 0;
        for (; x; x -= lowbit(x)) {
            ans = max(ans, bit[x]);
        }
        return ans;
    }
};
// 2維BIT
// 用BIT加速
// DP過程中只需要
// 1. 求前面區間DP結果的最大值
// 2. 單點更新dp[i]
// 而且H皆不重複，所以我們可以把DP[i]變成DP[H_i]，這樣不用判斷h[j] <
// h[i]，直接可以算出滿足高度比當前H_i小而且分數最大的DP狀態
signed main() {
    int N;
    cin >> N;
    vector<int> height(N);
    vector<int> gain(N);

    for (int i = 0; i < N; i++) {
        cin >> height[i];
    }

    for (int i = 0; i < N; i++) {
        cin >> gain[i];
    }

    // dp[H_i] 表示以H_i高度爲結尾的最大獲得分數
    // dp[H_i] = max(w[i], 最大的dp[H_j] + w[i])
    BITMax DP_BIT(N);
    for (int i = 0; i < N; i++) {
        int previous_max = DP_BIT.query(height[i]);
        int dp_val = max(gain[i], previous_max + gain[i]);
        DP_BIT.update(height[i], dp_val);
    }
    cout << DP_BIT.query(N) << '\n';
}

// 普通的LIS DP
void tle_main() {
    int N;
    cin >> N;
    vector<int> h(N);
    vector<int> w(N);

    for (int i = 0; i < N; i++) {
        cin >> h[i];
    }

    for (int i = 0; i < N; i++) {
        cin >> w[i];
    }

    // dp[i] 表示以i索引結尾的最大獲得分數
    // dp[i] = max(w[i], dp[j] + w[i]) 對所有滿足h[j] < h[i]且j < i的j
    vector<int> dp(N);
    int ans = -1;

    for (int i = 0; i < N; i++) {
        int previous_max_score = 0;
        for (int j = 0; j < i; j++) {
            if (h[j] < h[i]) {
                previous_max_score = max(previous_max_score, dp[j]);
            }
        }
        dp[i] = max(w[i], previous_max_score + w[i]);
        ans = max(dp[i], ans);
    }
    cout << ans << '\n';
}
