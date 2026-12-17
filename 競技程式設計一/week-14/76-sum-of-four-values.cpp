#include "bits/stdc++.h"
#define int long long
using namespace std;

vector<vector<int>> solve(vector<pair<int, int>> nums, int target) {
    sort(nums.begin(), nums.end());

    int n = nums.size();
    vector<vector<int>> ans;

    // 固定兩個數字，向後進行雙指針
    // 最後一個會是[n-4],[n-3]爲i,j
    // l,r 是n-2, n-1
    for (int i = 0; i < n - 3; i++) {
        for (int j = i + 1; j < n - 2; j++) {
            // 左右指針，保證j < l
            int l = j + 1;
            int r = n - 1;
            // 保證 l < r
            // 因此i < j < l < r
            while (l < r) {
                int sum = nums[i].first + nums[j].first + nums[l].first + nums[r].first;

                if (sum == target) {
                    // 找到任意解即可
                    ans.push_back({nums[i].second, nums[j].second, nums[l].second, nums[r].second});
                    return ans;
                } else if (sum < target) {
                    // 比target小，向左洞
                    l++;
                } else {
                    // 比target大，向右縮
                    r--;
                }
            }
        }
    }
    return ans;
}

signed main() {
    int N, target;
    cin >> N >> target;
    vector<pair<int, int>> nums(N);

    for (int i = 0; i < N; i++) {
        int value;
        cin >> value;
        // 值, 索引
        nums[i] = make_pair(value, i + 1);
    }

    auto ans = solve(nums, target);
    if (ans.empty()) {
        cout << "IMPOSSIBLE\n";
    } else {
        for (auto x : ans[0]) {
            cout << x << ' ';
        }
        cout << '\n';
    }
}
