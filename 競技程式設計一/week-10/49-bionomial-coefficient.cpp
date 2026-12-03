#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 1e7 + 1;
int factorial[MAXN];
// 模反元素：a*b和1在模M下同模，則b是模M下的模反預算
// a/b % M = (a * b^-1) % M
// 更多優化：modinv遞推
// 因爲a! = (a-1)! * a
// 所以 a!的模反元素 = ((a-1)! * a)的模反元素
// 根據乘法交換律：ab的模反元素 = a的模反元素 * b模反元素
// 於是有modinv[a] = modinv[a-1] * a可以由大到小建表
pair<int, int> extgcd(int a, int b) {
    if (b == 0) {
        // gcd(a,0)=a
        return {1, 0};
    }
    auto [px, py] = extgcd(b, a % b);
    // ax+by = gcd(a,b) = gcd(b, a % b) = gcd(b, a - [a / b] b)，取下高斯
    return {py, px - a / b * py};
}

int mod_inverse(int x, int m) { return (extgcd(x, m).first + m) % m; }

void init() {
    factorial[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        factorial[i] = factorial[i - 1] * i % MOD;
    }
}

signed main() {
    init();
    int t;
    // cout << mod_inverse(2, 5);
    cin >> t;
    while (t--) {
        // b * b^-1 = 1 (mod m)
        // a / b = a * b^-1 (mod m)
        // b^-1爲b的模反元素，只有在b和m互質時才可以算
        int a, b;
        cin >> a >> b;
        int ans = factorial[a];
        ans = ans * mod_inverse(factorial[b], MOD) % MOD;
        ans = ans * mod_inverse(factorial[a - b], MOD) % MOD;
        cout << ans << '\n';
    }
    return 0;
}
