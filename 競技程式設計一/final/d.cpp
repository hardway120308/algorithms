#include <bits/stdc++.h>
#define int long long
using namespace std;

// S + a * k = t (mod m) 線性同模方程
// a * k =  t - s( mod m)
// 令b = t - s
// 則方程爲a * k = b (mod m)
// 目標是找出k，即求a的模反元素

pair<int, int> extgcd(int a, int b) {
    if (b == 0)
        // gcd(a,0)=a
        // a*1+0=a
        return {1, 0};
    auto [px, py] = extgcd(b, a % b);
    return {py, px - a / b * py};
}

int mod_inverse(int a, int m) { return (extgcd(a, m).first + m) % m; }

int solve() {
    int s, t, a, m, L, R;
    cin >> s >> t >> a >> m >> L >> R;

    a %= m;
    int b = (t - s) % m;
    if (b < 0)
        b += m;

    // 特判不會動
    if (a == 0) {
        return (b == 0) ? (R - L + 1) : 0;
    }

    // 求ax + my = gcd(a,m)的解
    auto [x, y] = extgcd(a, m);
    int g = gcd(a, m);
    // 無modinv
    if (b % g != 0) {
        return 0;
    }

    // 正規化解，同除以g
    // 方程爲
    // a'x + m'y = 1
    // 所有整數解每m/g步循環一次，所以先把方程同除以g，求得最小週期和起點
    int m1 = m / g;
    int b1 = b / g;
    // x是模反元素，把x變成[0,m1-1]內的最小數，避免負數
    int inv = (x % m1 + m1) % m1;
    int k0 = b1 * inv % m1;

    // 找出第一個 >= L的解，避免負數除法
    int first = k0;
    if (first < L) {
        // 計算需要加入幾個週期m1，即上高斯[L-k0/m]
        // 無條件進位
        int q = (L - k0 + m1 - 1) / m1;
        first = k0 + q * m1;
    }

    if (first > R) {
        return 0;
    }
    return (R - first) / m1 + 1;
}

// 在第L次移動到第R次移動之，停在T的次數共有幾次
signed main() {
    int T;
    if (cin >> T) {
        while (T--) {
            cout << solve() << '\n';
        }
    }
    return 0;
}
