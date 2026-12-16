#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 2 * 1e5 + 1;

struct Item {
    int sum, MCS;
    // 這個區間靠近L的最大子陣列和
    int prefix_max;
    // 這個區間靠近R的最大陣列和
    int postfix_max;

    // 建構子，單個元素的MCS,Prefix_max和Postfix_max都相同，如果是負的就不選，否則選
    Item(int sum = 0) : sum(sum), MCS(max(sum, 0LL)), prefix_max(MCS), postfix_max(MCS) {}
    // 合並兩個區間
    friend Item operator+(const Item& L, const Item& R) {
        Item res(L.sum + R.sum);
        // MCS完全在左邊，MCS完全在右邊，MCS橫跨兩個陣列
        res.MCS = max({L.MCS, R.MCS, L.postfix_max + R.prefix_max});
        // L的prefix_max或者L到R的prefix_max
        res.prefix_max = max(L.prefix_max, L.sum + R.prefix_max);
        // R的postfix_max或者R到L的postfix_max
        res.postfix_max = max({R.postfix_max, R.sum + L.postfix_max});
        return res;
    }
};

vector<int> X;
Item seg[MAXN * 4];

void pull(int id) {
    // 合並左右區間
    seg[id] = seg[id * 2] + seg[id * 2 + 1];
}

void build(int L, int R, int id = 1) {
    if (L == R) {
        seg[id] = Item(X[L]);
        return;
    }

    int mid = (L + R) / 2;
    build(L, mid, 2 * id);
    build(mid + 1, R, id * 2 + 1);
    pull(id);
}

Item query(int qL, int qR, int L, int R, int id = 1) {
    if (qR < L or qL > R) {
        // 不在答案裏面，MCS是0
        return Item(0);
    }
    if (qL <= L and R <= qR) {
        return seg[id];
    }
    int mid = (L + R) / 2;
    Item ans1 = query(qL, qR, L, mid, 2 * id);
    Item ans2 = query(qL, qR, mid + 1, R, 2 * id + 1);
    return ans1 + ans2;
}

void update(int k, int x, int L, int R, int id = 1) {
    if (L == R and L == k) {
        seg[id] = Item(x);
        return;
    }

    int mid = (L + R) / 2;
    if (L <= k and k <= mid) {
        update(k, x, L, mid, 2 * id);
    } else {
        update(k, x, mid + 1, R, 2 * id + 1);
    }
    pull(id);
}

signed main() {
    int n, m;
    cin >> n >> m;
    X.assign(n, 0);
    for (int i = 0; i < n; i++) {
        cin >> X[i];
    }
    build(0, n - 1);
    while (m--) {
        int k, x;
        cin >> k >> x;
        k--;
        update(k, x, 0, n - 1);
        cout << seg[1].MCS << '\n';
    }
}
