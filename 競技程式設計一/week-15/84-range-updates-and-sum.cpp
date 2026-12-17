#include "bits/stdc++.h"
#define int long long
using namespace std;

// 懶惰標記代表要對這個區間做tag的事情，但還沒處理
struct Node {
    int val;
    int tag1 = 0;
    int tag2 = -1;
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

        int lc = id * 2;
        int rc = id * 2 + 1;

        // 先處理覆蓋
        if (seg[id].tag2 != -1) {
            int x = seg[id].tag2;

            seg[lc].tag2 = x;
            seg[rc].tag2 = x;

            // 清除原本的加值tag
            seg[lc].tag1 = 0;
            seg[rc].tag1 = 0;

            seg[id].tag2 = -1;
        }

        // 再處理加值
        if (seg[id].tag1 != 0) {
            if (seg[lc].tag2 != -1) {
                // 有覆蓋值，則tag1直接加到tag2上
                seg[lc].tag2 += seg[id].tag1;
            } else {
                // 正常更新tag1
                seg[lc].tag1 += seg[id].tag1;
            }
            if (seg[rc].tag2 != -1) {
                // 有覆蓋值，則tag1直接加到tag2上
                seg[rc].tag2 += seg[id].tag1;
            } else {
                // 正常更新tag1
                seg[rc].tag1 += seg[id].tag1;
            }

            seg[id].tag1 = 0;
        }
    }

  public:
    SegmentTree(int n, vector<int> x) {
        this->seg.assign(4 * n, Node{});
        this->data = x;
    }
    /// [L,R]區間和代表這個區間的節點id
    inline int get_val(int l, int r, int id) {
        // 沒有改值Tag
        int len = r - l + 1;
        if (seg[id].tag2 != -1) {
            return len * (seg[id].tag2 + seg[id].tag1);
        }

        return seg[id].val + len * seg[id].tag1;
    }
    void build(int L, int R, int id = 1) {
        if (L == R) {
            seg[id] = Node{data[L], 0, -1};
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
        int mid = (L + R) / 2;
        return query(qL, qR, L, mid, 2 * id) + query(qL, qR, mid + 1, R, 2 * id + 1);
    }
    void update_add(int qL, int qR, int val, int L, int R, int id = 1) {
        // 完全不在[qL,qR]內
        if (qR < L or R < qL) {
            return;
        }
        // 完全在[qL,qR]內
        if (qL <= L and R <= qR) {
            if (seg[id].tag2 != -1) {
                // 有區間指定值，把加的值直接放到tag2上
                seg[id].tag2 += val;
            } else {
                seg[id].tag1 += val;
            }
            return;
        }
        // 先把懶惰標記下推
        push(L, R, id);
        // 分別遞迴更新左右子樹
        int mid = (L + R) / 2;
        update_add(qL, qR, val, L, mid, 2 * id);
        update_add(qL, qR, val, mid + 1, R, 2 * id + 1);
        // 遞迴之後更新本節點資料
        pull(L, R, id);
    }

    void update_modify(int qL, int qR, int val, int L, int R, int id = 1) {
        // 完全不在[qL,qR]內
        if (qR < L or R < qL) {
            return;
        }
        // 完全在[qL,qR]內
        if (qL <= L and R <= qR) {
            seg[id].tag1 = 0;
            seg[id].tag2 = val;
            return;
        }
        // 先把懶惰標記下推
        push(L, R, id);
        // 分別遞迴更新左右子樹
        int mid = (L + R) / 2;
        update_modify(qL, qR, val, L, mid, 2 * id);
        update_modify(qL, qR, val, mid + 1, R, 2 * id + 1);
        // 遞迴之後更新本節點資料
        pull(L, R, id);
    }
};

signed main() {
    int N, Q;
    vector<int> data;
    cin >> N >> Q;
    data.resize(N);
    for (int i = 0; i < N; i++) {
        cin >> data[i];
    }

    SegmentTree tree(N, data);

    tree.build(0, N - 1);
    while (Q--) {
        int action;
        cin >> action;
        if (action == 1) {
            // 區間加值
            int a, b, x;
            cin >> a >> b >> x;
            a--;
            b--;
            tree.update_add(a, b, x, 0, N - 1);
        } else if (action == 2) {
            // 區間改值
            int a, b, x;
            cin >> a >> b >> x;
            a--;
            b--;
            tree.update_modify(a, b, x, 0, N - 1);
        } else {
            int a, b;
            cin >> a >> b;
            a--;
            b--;
            cout << tree.query(a, b, 0, N - 1) << '\n';
        }
    }
}
