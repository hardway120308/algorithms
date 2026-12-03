#include <bits/stdc++.h>
#define vi vector<int>
#define int long long
using namespace std;
int N, K;
int count_for_this_prime(int prime) { return N / prime; }

void inclusion_exclusion_principle(vector<int>& elements) {
    // subset bitmask
    int S = (1 << elements.size());
    int ans = 0;
    for (int bitmask = 1; bitmask < S; bitmask++) {
        int flag = -1;
        int base = 1;
        bool exceed = false;

        for (int i = 0; i < elements.size(); i++) {
            if ((1 << i) & bitmask) {
                // 大數處理 base * elements[i] > N
                if (base > N / elements[i]) {
                    exceed = true;
                    break;
                }
                base *= elements[i];
                // 看此子集合有多少個元素決定flag
                flag *= -1;
            }
        }

        if (exceed)
            continue;

        ans += flag * count_for_this_prime(base);
    }
    cout << ans << '\n';
}

signed main() {
    cin >> N >> K;
    vector<int> elements;

    for (int i = 0; i < K; i++) {
        int x;
        cin >> x;
        elements.emplace_back(x);
    }

    // 計算每個質因數的倍數，再進行排容
    inclusion_exclusion_principle(elements);
}
