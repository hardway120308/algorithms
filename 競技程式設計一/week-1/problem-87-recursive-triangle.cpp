#include <bits/stdc++.h>

using namespace std;

signed main() {
    int n;
    cin >> n;

    vector<int> a;
    a.reserve(n);
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        // k >= 2 時，a_k == 1 不會改變 T_{k-1}，可直接略過
        if (i == 0 || x > 1) {
            a.push_back(x);
        }
    }

    int m = a.size();
    vector<long long> H(m);
    H[0] = a[0];
    for (int k = 1; k < m; ++k) {
        H[k] = H[k - 1] * a[k];
    }

    long long totalRows = H.back();
    string cur, nxt;
    cur.reserve(2 * totalRows - 1);
    nxt.reserve(2 * totalRows - 1);

    for (long long r = 0; r < totalRows; ++r) {
        // 第 1 層：T_1
        // 把row 對應到 小三角形T1的列索引
        int q0 = r % a[0];
        // 空白數量
        int pad0 = a[0] - 1 - q0;
        // 星號數量
        int stars = 2 * q0 + 1;

        cur.clear();
        cur.append(pad0, ' ');
        cur.append(stars, '*');
        if (m > 1) {
            cur.append(pad0, ' ');
        }

        // 第 2..m 層：由 T_{k-1} 的該列組裝出 T_k 的該列
        for (int k = 1; k < m; ++k) {
            long long subH = H[k - 1];
            long long q = (r / subH) % a[k];
            long long pad = (a[k] - 1 - q) * subH;

            nxt.clear();
            nxt.append(pad, ' ');
            for (long long i = 0; i <= q; ++i) {
                if (i > 0)
                    nxt.push_back(' ');
                nxt.append(cur);
            }
            if (k + 1 < m) {
                nxt.append(pad, ' ');
            }
            swap(cur, nxt);
        }

        while (!cur.empty() && cur.back() == ' ') {
            cur.pop_back();
        }
        cout << cur << '\n';
    }

    return 0;
}
