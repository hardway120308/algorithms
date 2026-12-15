from functools import lru_cache


def solve(s):

    @lru_cache(None)
    # 回傳字串x被Encode之後的最小長度
    def f(x):
        n = len(x)

        # 不改變，直接就是len(x)
        ans = n

        # 是一個重複的prefix
        # p爲repeatedString的長度
        for p in range(1, n):
            # 整個n都是prefix prefix prefix ...
            # 所以prefix長度必須整除n
            if n % p != 0:
                continue

            # 重複多少次
            repeatedTimes = n // p

            # 是重複repeatedTimes
            if x == x[:p] * repeatedTimes:
                # '[', ']', repeatedTimes
                cost = f(x[:p]) + len(str(repeatedTimes)) + 2
                ans = min(ans, cost)

        # 分成兩部分，枚舉分界點
        for i in range(1, n):
            ans = min(ans, f(x[:i]) + f(x[i:]))

        return ans

    return f(s)


t = int(input())

for _ in range(t):
    s = input()
    print(solve(s))
