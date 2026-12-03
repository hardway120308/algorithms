#include <bits/stdc++.h>
#define int long long
using namespace std;

int gcd(int a, int b) {
    if (b == 0)
        return abs(a);
    return gcd(b, a % b);
}

pair<int, int> extgcd(int a, int b) {
    if (b == 0)
        return {1, 0};
    auto [px, py] = extgcd(b, a % b);
    return {py, px - a / b * py};
}

// 不處理反射，而是把球桌變成一個無限大的平面
signed main() {
    int N, M, X, Y, VX, VY;
    cin >> N >> M >> X >> Y >> VX >> VY;

    // VX == 0 或 VY == 0特判
    if (VX == 0) {
        if (X != 0 && X != N) {
            cout << -1 << '\n';
            return 0;
        }
        cout << X << ' ' << (VY > 0 ? M : 0) << '\n';
        return 0;
    }
    if (VY == 0) {
        if (Y != 0 && Y != M) {
            cout << -1 << '\n';
            return 0;
        }
        cout << (VX > 0 ? N : 0) << ' ' << Y << '\n';
        return 0;
    }

    // 洞在：(aW, bH)
    // x(t)=x+vx*t
    // y(t)=y+vy*t
    // (aW,bH)經過這條直線
    // aW=x+vx*t
    // bH=y+vy*t
    // t=(aW-x) / vx = (bH-y) / vy
    // a*W*Vy-Vy*x = b*H*vx-vx*y
    // a*W*Vy-b*H*Vx = Vy*x-Vx*y
    // pa-qb=A
    int A = VY * X - VX * Y;
    int p = N * VY;
    int q = M * VX;
    int G = gcd(p, q);
    if (A % G == 0) {
        // 用abs算extgcd
        auto [a, b] = extgcd(abs(p), abs(q));
        if (p < 0)
            a *= -1;
        if (q < 0)
            b *= -1;
        // 修正G成A
        a *= A / G;
        b *= A / G * -1;

        // pa0-qb0=A
        // pa1-qb1=A
        // p(a1-a0) = q(b1-b0)
        // a1-a0=q*t
        // b1-b0=p*t
        // p,q除上p,q的gcd得到最小步長
        // 通解調整：a' = a + k * (q / G), b' = b + k * (p / G)
        // 找出 t = (a'*N - X) / VX > 0 且最小的那一組 (a, b)
        int da = q / G;
        int db = p / G;
        // 統一讓 (da, db) 代表讓a往正方向增加的步長
        if (da < 0) {
            da = -da;
            db = -db;
        }

        // X上升，移動到最接近X的且大於X的位置
        if (VX > 0) {
            int k = (X / N - a) / da;
            a += k * da;
            b += k * db;
            while (a * N <= X) {
                a += da;
                b += db;
            }
            while ((a - da) * N > X) {
                a -= da;
                b -= db;
            }
        } else { // X下降，移動到最接近X的且小於X的位置
            int k = (X / N - a) / da;
            a += k * da;
            b += k * db;
            while (a * N >= X) {
                a -= da;
                b -= db;
            }
            while ((a + da) * N < X) {
                a += da;
                b += db;
            }
        }

        // 判斷是四個角落的哪一個，x鏡射一次在右，再一次在左，以此類推
        // y類似
        int x_side = (a % 2 + 2) % 2;
        int y_side = (b % 2 + 2) % 2;
        if (x_side == 1 and y_side == 1) {
            cout << N << ' ' << M << '\n';
        }
        if (x_side == 0 and y_side == 1) {
            cout << 0 << ' ' << M << '\n';
        }
        if (x_side == 1 and y_side == 0) {
            cout << N << ' ' << 0 << '\n';
        }
        if (x_side == 0 and y_side == 0) {
            cout << 0 << ' ' << 0 << '\n';
        }
    } else {
        cout << -1 << '\n';
    }
}
