#include <bits/stdc++.h>

using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> P(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        long long x;
        cin >> x;
        P[i + 1] = P[i] + x;
    }

    vector<int> st_min, st_max;
    int ans = 0;

    // 考慮一個前綴和陣列P，一個區間[a,b)長度爲b-a合法當
    // 對於所有在[a,b)範圍內的k，Pk-Pa >= 0 i.e. Pk >= Pa
    // 對於所有在[a,b)範圍內的k，Pb-Pk >= 0 i.e. Pb >= Pk
    // 也就是說Pa是所有Pk的最小值，Pb是所有Pk的最大值
    for (int b = 0; b <= n; b++) {
        // 區間[a,b]，找a
        long long pb = P[b];

        // 1. 處理 prefix sum >= 0 條件
        // 性質：索引 x 嚴格遞增，對應的前綴和 P[x] 非嚴格遞增（單調遞增棧）
        // 目的：存放「目前為止所有合法的起點 x」（滿足區間 [x, b] 內的最小值就是 P[x]）
        while (!st_min.empty() && P[st_min.back()] > pb) {
            // 若 P[x] > pb，表示區間 [x+1..b] 的前綴和 (pb - P[x]) < 0，已違規。（Pb必須> Pa）
            // 且未來無論 b 怎麼往右擴展，這個負數前綴和都會被包進去，所以 x 永久淘汰。
            st_min.pop_back();
        }
        // 迴圈結束後：st_min 裡剩下的每個 x，都滿足 P[k] >= P[x]。

        // 2. 處理 suffix sum >= 0 條件
        // 性質：索引 j 嚴格遞增，對應的前綴和 P[j] 嚴格遞減（單調遞減棧）
        // 目的：存「可能會讓後綴和變負數的阻擋點 j（最大值候選）」
        while (!st_max.empty() && P[st_max.back()] <= pb) {
            // 若 P[j] <= pb，表示 j 對當前的 b 不會造成負後綴和 (pb - P[j] >= 0)。
            // 且對未來的 c > b 而言：如果 P[c] < P[j]，那必定也有 P[c] < pb，
            // 而 b 比 j 更靠右，所以「離 c 最近的違規點」只會是 b 而不可能是 j，因此 j 永久沒用。
            st_max.pop_back();
        }
        // 迴圈結束後：st_max.back() 就是 L(b) —— 在 b 左側最靠右、且滿足 P[j] > pb 的違規點。
        // 若想避開所有違規點，起點 x 必須嚴格大於 st_max.back()（即 x > L(b)）。

        // a的左界
        int left_bound = st_max.empty() ? -1 : st_max.back();
        // 找到ST_MIN中值第一個大於左界的
        auto it = upper_bound(st_min.begin(), st_min.end(), left_bound);
        if (it != st_min.end()) {
            // 陣列長度
            ans = max(ans, b - *it);
        }

        st_min.push_back(b);
        st_max.push_back(b);
    }

    cout << ans << "\n";
}

int main() {
    int t;
    if (cin >> t) {
        while (t--)
            solve();
    }
    return 0;
}
