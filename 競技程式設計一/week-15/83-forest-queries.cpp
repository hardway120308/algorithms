#include "bits/stdc++.h"
#define int long long
using namespace std;
inline int lowbit(int x) { return x & -x; }
// BIT是1-indexed，所以更新時候也需要是1-indexed
// 全部操作都是1-indexed
/// 維護data的前綴和Sx
class BIT {
    vector<int> bit;
    int n;

  public:
    BIT(int n) {
        this->bit.assign(n + 1, 0);
        this->n = n;
    }
    // 將data[p] += val
    void add(int x, int val) {
        for (; x <= this->n; x += lowbit(x)) {
            bit[x] += val;
        }
    }
    // 查詢Sx的和
    int query(int x) {
        long long sum = 0;
        for (; x; x -= lowbit(x)) {
            sum += bit[x];
        }
        return sum;
    }
    // 1-indexed
    int sum(int L, int R) { return this->query(R) - this->query(L - 1); }
};
// 2維BIT
class BIT2D {
    vector<BIT> bit2d;
    int n;
    int m;

  public:
    BIT2D(int n, int m) {
        this->n = n;
        this->m = m;
        this->bit2d.assign(n + 1, BIT(m));
    }

    // 從x開始更新，一直更新到更高layer的BIT
    void add(int x, int y, int val) {
        for (; x <= this->n; x += lowbit(x)) {
            this->bit2d[x].add(y, val);
        }
    }
    int query(int x, int y) {
        long long sum = 0;
        for (; x; x -= lowbit(x)) {
            sum += this->bit2d[x].query(y);
        }
        return sum;
    }
    // 1-indexed
    int sum(int x1, int y1, int x2, int y2) {
        // 排容
        return this->query(x2, y2) - this->query(x2, y1 - 1) - this->query(x1 - 1, y2) + this->query(x1 - 1, y1 - 1);
    }
};
signed main() {
    cin.tie(nullptr);
    cout.sync_with_stdio(false);
    int n, q;
    cin >> n >> q;
    BIT2D fenwick(n, n);
    vector<string> graph(n + 1);
    for (int i = 1; i <= n; i++) {
        string x;
        cin >> x;
        graph[i] = '.' + x;
        for (int j = 1; j <= n; j++) {
            if (graph[i][j] == '*') {
                fenwick.add(i, j, 1);
            }
        }
    }
    while (q--) {
        int action;
        cin >> action;
        if (action == 1) {
            // 更新值
            int x, y;
            cin >> x >> y;
            int val = 0;
            val = graph[x][y] == '*' ? -1 : 1;
            fenwick.add(x, y, val);
            if (val == -1) {
                graph[x][y] = '.';
            } else {
                graph[x][y] = '*';
            }
        } else {
            int x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;
            cout << fenwick.sum(x1, y1, x2, y2) << '\n';
        }
    }
}
