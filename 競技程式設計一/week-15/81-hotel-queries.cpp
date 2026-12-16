#include "bits/stdc++.h"
using namespace std;

#define int long long

inline const int MAXN = 2 * 1e5 + 1;
inline const int NEGATIVE_INF = -1e9;
int seg[4 * MAXN];
vector<int> hotels;

void pull(int id) { seg[id] = max(seg[2 * id], seg[2 * id + 1]); }

void build(int L, int R, int id = 1) {
    if (L == R) {
        seg[id] = hotels[L];
        return;
    }

    int mid = (L + R) / 2;
    build(L, mid, 2 * id);
    build(mid + 1, R, 2 * id + 1);
    pull(id);
}

// 在線段樹上同時二分搜和線段樹更新
// 回傳Hotel ID
int query_and_update(int query_val, int L, int R, int id = 1) {
    if (L == R) {
        // 這個Hotel少去Group人數的Romm
        seg[id] -= query_val;
        // 回傳旅館編號
        return L;
    }
    int mid = (L + R) / 2;
    int ans;
    // query_val比左子樹的最大值大，所以最接近但大於query_val的值在左子樹
    if (seg[2 * id] >= query_val) {
        ans = query_and_update(query_val, L, mid, 2 * id);
    } else { // query_val 在右子樹
        ans = query_and_update(query_val, mid + 1, R, 2 * id + 1);
    }
    pull(id);
    return ans;
}

// 最大值線段樹+二分搜尋
// 使用最大值線段樹查詢這個區間的最大
// 使用二分搜找到第一個符合的
// 並且使用hotel後更新
signed main() {
    int N, M;
    cin >> N >> M;

    hotels.assign(N, 0);

    for (int i = 0; i < N; i++) {
        cin >> hotels[i];
    }

    build(0, N - 1);

    for (int i = 0; i < M; i++) {
        int x;
        cin >> x;
        if (seg[1] < x) {
            cout << 0 << " ";
        } else {
            cout << query_and_update(x, 0, N - 1) + 1 << " ";
        }
    }
    cout << '\n';
}
