#include <bits/stdc++.h>
#define int long long
using namespace std;

int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// 求x,y 滿足ax+by=gcd(a,b)
// 如果要求ax+by=S，x,y要乘上S/gcd(a,b)
pair<int, int> extgcd(int a, int b) {
    if (b == 0)
        // gcd(a,0)=a
        // a*1+0=a
        return {1, 0};
    auto [px, py] = extgcd(b, a % b);
    return {py, px - a / b * py};
}

signed main() {
    int T;
    cin >> T;
    while (T--) {
        int N, S, K;
        cin >> N >> S >> K;
        // Possible or not:
        // S+nK = 0 (mod N)
        // S+nK = a*N
        // a*N-nK = S
        // 根據貝祖定理：ax+by=c且a,b爲整數，則存在整數解(x,y)若且唯若gcd(a,b)|c
        // 所以a*N-nK = S有解 iff gcd(N, K) | S，可以用extgcd找出a,n
        int g = gcd(N, K);

        if (S % g != 0) {
            cout << -1 << '\n';
            continue;
        }

        auto [a, n] = extgcd(N, K);
        // 正規化解
        // 乘上-S/g的得到c=S而不是c=gcd(N,K)的(x,y)
        n *= S / g * -1;
        // a*N-n0*K=S
        // a*N-n1*K=S
        // (n1-n0)K=S
        // (n1-n0) = S/K
        // 兩個解相差S/K的整數倍
        // 所以對N/K取模得到正的最小解
        n %= N / g;
        if (n < 0)
            n += N / g;
        cout << n << '\n';
    }
}
