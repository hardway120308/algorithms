#include "bits/stdc++.h"
#define int long long
using namespace std;

const int MOD = 1e9 + 7;
using Matrix = vector<vector<int>>;

// 進行矩陣乘法A*B
Matrix multiply(const Matrix& A, const Matrix& B) {
    int n = (int)A.size();
    Matrix C(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            if (A[i][k] == 0)
                continue;
            for (int j = 0; j < n; ++j) {
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
            }
        }
    }
    return C;
}

Matrix mat_pow(Matrix base, int exp) {
    int n = (int)base.size();
    // 初始化爲Identity
    Matrix res(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i)
        res[i][i] = 1;

    while (exp > 0) {
        if (exp & 1) // 最低位有1，奇數次方，需要先乘一次base
            res = multiply(res, base);
        // base 平方
        base = multiply(base, base);
        // 指數 / 2
        exp >>= 1;
    }
    return res;
}

signed main() {
    int n, m;
    int k;
    cin >> n >> m >> k;

    Matrix adj(n, vector<int>(n, 0));
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        // 設定ADj Matrix，可能有複數條邊
        adj[a][b] += 1;
    }

    // A這個矩陣的k次方等於的0,n-1這個欄位代表從0走到n-1的恰巧走k步的方法數
    Matrix ans = mat_pow(adj, k);
    cout << ans[0][n - 1] % MOD << '\n';
}
