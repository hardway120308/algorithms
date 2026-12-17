#include "bits/stdc++.h"
using namespace std;

int main() {
    int N;
    cin >> N;

    vector<pair<int, int>> wires(N);
    for (int i = 0; i < N; ++i) {
        cin >> wires[i].first >> wires[i].second;
    }

    // 依照底部座標 x1 由小到大排序
    // 則兩條電路i,j不相交：x2i<x2j
    // 相交x2i>=x2j
    sort(wires.begin(), wires.end());

    // 找出最長的嚴格遞減子序列長度K
    // K爲答案（至少需要K層，否則它們都會相交）
    // 嚴格遞減子序列=原始資料取負再做LIS

    // tails[k]代表長度爲k+1的Sequence中，最小的結尾元素
    vector<int> tails;

    for (int i = 0; i < N; ++i) {
        int val = -wires[i].second;
        auto it = lower_bound(tails.begin(), tails.end(), val);
        // 貪心更新，如果比所有tails元素都大，則可以接在結尾，增加長度
        // 否則，可以更新tails中第一個大於或等於x的人變成x，降低最小結尾門檻
        // 因爲tails[it-1]< x，所以可以接一個x在後面
        if (it == tails.end()) {
            tails.push_back(val);
        } else {
            *it = val;
        }
    }

    cout << tails.size() << "\n";

    return 0;
}
