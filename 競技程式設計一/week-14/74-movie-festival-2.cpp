#include <bits/stdc++.h>
using namespace std;

signed main() {
    int n, k;
    cin >> n >> k;
    vector<pair<int, int>> movies;
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        movies.push_back({b, a});
    }
    // 貪心取結束時間早的
    sort(movies.begin(), movies.end());

    // 儲存不同人的電影結束時間（因爲有重複時間所以要用multiset）
    multiset<int> ends;
    for (int i = 0; i < k; i++) {
        ends.insert(0);
    }

    int ans = 0;

    // 按照電影結束時間排序，每次把電影分配給能觀看它、且上一部電影結束時間最晚（最接近）的人。
    for (auto [b, a] : movies) {
        // 結束時間 嚴格大於 的
        // it的前一個會是 結束時間 小於 開始時間，it-1可以看
        auto it = ends.upper_bound(a);

        // 沒有人能夠看這個電影
        if (it == ends.begin()) {
            continue;
        }

        --it;

        // 此人現在結束時間是b
        ends.erase(it);
        ends.insert(b);

        ans++;
    }

    cout << ans << '\n';
}
