import sys

sys.setrecursionlimit(10000)
n = int(input())

graph = [[] for _ in range(n)]
depths = [0] * n
D = 0
node = -1


# find the farthest node of u
def dfs(u: int, parent: int = -1, dist: int = 0):
    global D, node
    depths[u] = dist
    for v in graph[u]:
        if parent == v:
            continue
        dfs(v, u, dist + 1)
    if dist > D:
        D = dist
        node = u


for _ in range(n - 1):
    a, b = map(int, input().split())
    a -= 1
    b -= 1
    graph[a].append(b)
    graph[b].append(a)

# 三次DFS求兩個端點
dfs(0)
D = -1
# A
dfs(node)
depths_A = depths
depths = [0] * n
# B
D = -1
dfs(node)
depths_B = depths

ans = []
for i in range(n):
    ans.append(str(max(depths_A[i], depths_B[i])))

print(" ".join(ans))
