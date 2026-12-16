#include <bits/stdc++.h>
#define int long long
using namespace std;
const int INF = 1e10;
class SegmentTree {
    /// Complete Binary Tree,
    /// Parent = id // 2,
    /// Children = id * 2 and id * 2 + 1,
    /// Use 1-indexed
    vector<int> seg;
    vector<int> data;

  private:
    inline void pull(int id) { seg[id] = min(seg[id * 2], seg[id * 2 + 1]); }

  public:
    SegmentTree(int n, vector<int> x) {
        seg.assign(4 * n, 0);
        data = x;
    }
    void build(int left, int right, int id = 1) {
        if (left == right) {
            seg[id] = data[left];
            return;
        }
        int mid = (left + right) / 2;
        build(left, mid, 2 * id);
        build(mid + 1, right, 2 * id + 1);
        pull(id);
    }
    int query(int qL, int qR, int L, int R, int id = 1) {
        // 完全不在[qL,qR]內
        if (qR < L or R < qL) {
            return INF;
        }
        // 完全在[qL,qR]內
        if (qL <= L and R <= qR) {
            return seg[id];
        }
        // 不完全在[qL,qR]裏面，分別遞迴左右子節點
        int mid = L + (R - L) / 2;
        return min(query(qL, qR, L, mid, 2 * id), query(qL, qR, mid + 1, R, 2 * id + 1));
    }
    void update(int p, int val, int l, int r, int id = 1) {
        // 要修改的節點不在這個區間
        if (p < l || r < p) {
            return;
        }
        // 遞迴到子節點
        if (l == r) {
            seg[id] = val;
            return;
        }
        // 分別遞迴更新左右子樹
        int mid = l + (r - l) / 2;
        update(p, val, l, mid, 2 * id);
        update(p, val, mid + 1, r, 2 * id + 1);
        // 更新本節點資料
        pull(id);
    }
};

signed main() {
    int N, Q;
    cin >> N >> Q;

    vector<int> A(N);
    for (int i = 0; i < N; i++) {
        cin >> A[i];
    }

    SegmentTree seg(N, A);

    seg.build(0, N - 1);

    while (Q--) {
        int action, a, b;
        cin >> action >> a >> b;
        if (action == 1) {
            a--;
            seg.update(a, b, 0, N - 1);
        } else {
            // Data索引0-indexed
            a--;
            b--;
            int ans = seg.query(a, b, 0, N - 1);
            cout << ans << '\n';
        }
    }
}
