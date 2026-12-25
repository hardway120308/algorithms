#include <bits/stdc++.h>
using namespace std;

int M, target;
vector<int> sticks;
vector<char> failedMask;

// completed: 已填滿的桶數 (0 ~ 2)
// curSum:    當前桶已累積的長度
// startIdx:  本層從哪個索引開始選，避免桶內重複排列
// mask:      已使用棒子的位元遮罩
bool dfs(int completed, int curSum, int startIdx, int mask) {
    if (completed == 3)
        return true;
    if (curSum == 0 && failedMask[mask])
        return false;

    int prev = -1;
    for (int i = startIdx; i < M; i++) {
        if ((mask & (1 << i)) || sticks[i] == prev)
            continue;
        if (curSum + sticks[i] > target)
            continue;

        int nextSum = curSum + sticks[i];
        int nextMask = mask | (1 << i);

        bool ok = (nextSum == target) ? dfs(completed + 1, 0, 0, nextMask) : dfs(completed, nextSum, i + 1, nextMask);

        if (ok)
            return true;

        prev = sticks[i];

        if (curSum == 0 || nextSum == target) {
            if (curSum == 0)
                failedMask[mask] = 1;
            return false;
        }
    }

    if (curSum == 0)
        failedMask[mask] = 1;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    while (N--) {
        cin >> M;
        sticks.assign(M, 0);
        int sum = 0, maxLen = 0;
        for (int i = 0; i < M; i++) {
            cin >> sticks[i];
            sum += sticks[i];
            maxLen = max(maxLen, sticks[i]);
        }

        if (M < 4 || sum % 4 != 0 || maxLen > sum / 4) {
            cout << "no\n";
            continue;
        }

        target = sum / 4;
        sort(sticks.begin(), sticks.end(), greater<int>());
        failedMask.assign(1 << M, 0);

        cout << (dfs(0, 0, 0, 0) ? "yes\n" : "no\n");
    }
    return 0;
}
