# 狀態轉移：
# Case 1: U 放一個Guard，U的子代可以是任意狀態：
# dp[u][0] = 1 + min(dp[v][0],dp[v][1],dp[v][2]) (of all v)
# Case 2: U的子代放一個Guard，
# // 取所有子代中的最小值（可能這個子代沒有放Guard）
# S = min(dp[v][0], dp[v][1]) (of all v)
# // S + 0 if 已經在v放了Guard
# // S + dp[v][0] - dp[v][1] (additional cost)
# dp[u][1] = S + min of all v(dp[v][0] - min(dp[v][0], dp[v][1]))
# Case 3: U的父節點放一個，則U的子代必須都被它們的子代保護
# dp[u][2] = sigma dp[v][1] (for all v)
import sys

sys.setrecursionlimit(20000)

n = int(input())
graph = [[] for _ in range(n)]

for _ in range(n - 1):
    u, v = map(int, input().split())
    graph[u].append(v)
    graph[v].append(u)

INF = 10**9
dp = [[0] * 3 for _ in range(n)]


def dfs(u, parent):
    dp[u][0] = 1
    dp[u][1] = INF
    dp[u][2] = 0

    total = 0
    extra = INF

    for v in graph[u]:
        if v == parent:
            continue

        dfs(v, u)

        # dp[u][0] 代表u放一個guard的狀態，成本會是所有u的子節點v的最小成本和
        dp[u][0] += min(dp[v])
        # dp[u][2] 代表U的父節點放一個Guard，所以成本必須加上V在子代裏面放一個的狀況
        # 因爲u被u的父節點保護，所以v必須被它們的子節點保護
        dp[u][2] += dp[v][1]

        # 找S = v這個子代放或不放Guard的最小成本
        best = min(dp[v][0], dp[v][1])
        # 所有U的子代的S成本和
        total += best

        # Extra代表至少需要一個子代有放Guard
        # 如果有子代放了Guard的話，extra=0
        # 如果沒有，那extra = dp[v][0] - dp[v][1]，先扣去放在v節點子代Guard的成本，再加上放v節點Guard的成本
        extra = min(extra, dp[v][0] - best)

    if extra != INF:
        dp[u][1] = total + extra


dfs(0, -1)

print(min(dp[0][0], dp[0][1]))
