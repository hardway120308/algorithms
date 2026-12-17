#include "bits/stdc++.h"
#define int long long
using namespace std;

vector<int> slimes;
vector<int> prefix;
vector<vector<int>> memo;

int dp(int l, int r) {
    if (l == r)
        return 0;

    if (memo[l][r] != -1)
        return memo[l][r];

    int minCost = LLONG_MAX;

    for (int i = l; i < r; i++) {
        int cost1 = dp(l, i);
        int cost2 = dp(i + 1, r);

        // 合並左邊區間成一個，合並右邊區間成一個，再合並左右區間的成本（是r到l的區間和）
        int cost = cost1 + cost2 + prefix[r + 1] - prefix[l];

        minCost = min(minCost, cost);
    }

    return memo[l][r] = minCost;
}

signed main() {
    int N;
    cin >> N;

    slimes.resize(N);
    // 前綴和
    prefix.assign(N + 1, 0);
    memo.assign(N, vector<int>(N, -1));

    for (int i = 0; i < N; i++) {
        cin >> slimes[i];
        prefix[i + 1] = prefix[i] + slimes[i];
    }

    cout << dp(0, N - 1) << '\n';
}
