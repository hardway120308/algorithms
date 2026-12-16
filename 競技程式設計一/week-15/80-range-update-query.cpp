// 支援區間修改、區間查詢的Segment Tree
#include <bits/stdc++.h>
#define int long long
using namespace std;

// 懶惰標記代表要對這個區間做tag的事情，但還沒處理
struct Node {
    int val;
    int tag;
};

/// 查詢時候data是0-indexed，所以qL,qR,L,R都是從0開始
/// SegmentTree本身是1-indexed(id從1開始)
class SegmentTree {
    /// Complete Binary Tree,
    /// Parent = id // 2,
    /// Children = id * 2 and id * 2 + 1,
    /// Use 1-indexed
    vector<Node> seg;
    vector<int> data;

  private:
    void pull(int L, int R, int id) {
        int mid = (L + R) / 2;
        seg[id].val = get_val(L, mid, 2 * id) + get_val(mid + 1, R, 2 * id + 1);
    }
    // Lazy Tag下推
    void push(int L, int R, int id) {
        seg[id].val = get_val(L, R, id);
        seg[id * 2].tag += seg[id].tag;
        seg[id * 2 + 1].tag += seg[id].tag;
        seg[id].tag = 0;
    }

  public:
    SegmentTree(int n, vector<int> x) {
        this->seg.assign(4 * n, Node{});
        this->data = x;
    }
    /// [L,R]區間和代表這個區間的節點id
    inline int get_val(int l, int r, int id) { return (r - l + 1) * seg[id].tag + seg[id].val; }
    void build(int L, int R, int id = 1) {
        if (L == R) {
            seg[id] = Node{data[L], 0};
            return;
        }
        int mid = (L + R) / 2;
        build(L, mid, 2 * id);
        build(mid + 1, R, 2 * id + 1);
        pull(L, R, id);
    }
    int query(int qL, int qR, int L, int R, int id = 1) {
        // 完全不在[qL,qR]內
        if (qR < L or R < qL) {
            return 0;
        }
        // 完全在[qL,qR]內
        if (qL <= L and R <= qR) {
            return get_val(L, R, id);
        }
        // 下推懶惰標記（因爲要計算子節點）
        push(L, R, id);
        // 不完全在[qL,qR]裏面，分別遞迴左右子節點
        int mid = L + (R - L) / 2;
        return query(qL, qR, L, mid, 2 * id) + query(qL, qR, mid + 1, R, 2 * id + 1);
    }
    void update(int qL, int qR, int val, int L, int R, int id = 1) {
        // 完全不在[qL,qR]內
        if (qR < L or R < qL) {
            return;
        }
        // 完全在[qL,qR]內
        if (qL <= L and R <= qR) {
            seg[id].tag += val;
            return;
        }
        // 先把懶惰標記下推
        push(L, R, id);
        // 分別遞迴更新左右子樹
        int mid = (L + R) / 2;
        update(qL, qR, val, L, mid, 2 * id);
        update(qL, qR, val, mid + 1, R, 2 * id + 1);
        // 遞迴之後更新本節點資料
        pull(L, R, id);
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
        int action;
        cin >> action;
        if (action == 1) {
            int a, b, u;
            cin >> a >> b >> u;
            a--;
            b--;
            seg.update(a, b, u, 0, N - 1);
        } else {
            int k;
            cin >> k;
            k--;
            cout << seg.query(k, k, 0, N - 1) << '\n';
        }
    }
}
