#include <bits/stdc++.h>
#define int long long

using namespace std;

struct Project {
    int start, end, reward;
};

signed main() {
    int n;
    cin >> n;

    vector<Project> projects(n);
    for (int i = 0; i < n; ++i) {
        cin >> projects[i].start >> projects[i].end >> projects[i].reward;
    }

    // end => start，由小到大
    sort(projects.begin(), projects.end(), [](const Project& a, const Project& b) {
        if (a.end != b.end)
            return a.end < b.end;
        return a.start < b.start;
    });

    vector<int> ends(n);
    for (int i = 0; i < n; ++i) {
        ends[i] = projects[i].end;
    }

    // dp[i] 表示考慮排序後 projects[0..i-1] 的最大報酬
    vector<int> dp(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        // 兩種選擇，一種選第i項工作，獲得i的reward，然後二分搜尋找出最早的k滿足k的結束時間早於第i項工作的開始時間（必須在i前面）
        // 一種不選第i項，dp[i]=dp[i-1]
        const auto& cur = projects[i - 1];
        // 在 ends[0..i-1] 中找第一個 >= cur.start 的位置
        auto it = lower_bound(ends.begin(), ends.begin() + (i - 1), cur.start);
        int prev_idx = it - ends.begin() - 1;

        // 存在可以接着開始的工作就有報酬，否則只有第i項的工作
        int take = cur.reward + (prev_idx >= 0 ? dp[prev_idx + 1] : 0);
        dp[i] = max(dp[i - 1], take);
    }

    cout << dp[n] << '\n';
}
