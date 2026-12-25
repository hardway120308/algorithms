#include <bits/stdc++.h>
using namespace std;

string ans = "";
bool found = false;

bool check() {
    int n = ans.size();
    // 在放入新字元之前，前 n - 1 個字元已確保沒有相鄰重複子字串
    // 假設重複字串長度爲len
    for (int len = 1; len * 2 <= n; len++) {
        bool same = true;
        for (int k = 0; k < len; k++) {
            // 最後一個的後k字元 == 最後一個的後k字元再移動len長度
            if (ans[n - 1 - k] != ans[n - 1 - k - len]) {
                same = false;
                break;
            }
        }
        if (same)
            return false;
    }
    return true;
}

void dfs(int& i, int N, int L) {
    if (found)
        return;
    if (i == N) {
        for (int k = 0; k < (int)ans.size(); k++) {
            if (k > 0) {
                if (k % 64 == 0)
                    cout << '\n';
                else if (k % 4 == 0)
                    cout << ' ';
            }
            cout << ans[k];
        }
        cout << '\n' << ans.size() << '\n';
        found = true;
        return;
    }

    for (int j = 0; j < L && !found; j++) {
        char x = 'A' + j;

        ans.push_back(x);
        if (check()) {
            i++;
            dfs(i, N, L);
        }
        ans.pop_back();
    }
}

signed main() {
    int N, L;
    while (cin >> N >> L) {
        if (N == 0 and L == 0)
            break;
        ans.clear();
        found = false;
        int cnt = 0;
        dfs(cnt, N, L);
    }
    return 0;
}
