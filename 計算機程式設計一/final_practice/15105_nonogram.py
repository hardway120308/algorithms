import sys

sys.setrecursionlimit(1_000_000)


# 產生符合clues的一個row or col
# n是這個row, col 的長度
def generate(n, clues):
    if clues == [0]:
        return ["." * n]

    result = []

    # idx: 目前在填的黑色區塊
    # pos: 目前在填的格子索引（result中）
    # line: 目前的row, col字串
    def dfs(idx, pos, line):
        # 填完所有的黑色區塊，直接填滿.並return
        if idx == len(clues):
            result.append(line + "." * (n - pos))
            return

        # Minimum space needed for this block and all remaining blocks.
        remain = sum(clues[idx:]) + (len(clues) - idx - 1)

        for start in range(pos, n - remain + 1):
            # 在start-1到pos填入,
            # 在start開始填clues[idx]個#
            new_line = line + "." * (start - pos) + "#" * clues[idx]
            # 從start+clues[idx]開始填
            next_pos = start + clues[idx]

            # Add the required separator dot if another block follows.
            # 如果還有下一個黑色區塊，則填入一個.來分隔
            if idx + 1 < len(clues):
                new_line += "."
                next_pos += 1

            dfs(idx + 1, next_pos, new_line)

    dfs(0, 0, "")
    return result


def solve():
    n, m = map(int, input().split())

    rows = [list(map(int, input().split())) for _ in range(n)]
    cols = [list(map(int, input().split())) for _ in range(m)]

    candidates = [generate(m, clue) for clue in rows]
    grid = []

    def valid(col, row):
        length = row + 1
        # 這個col的資料
        line = "".join(grid[i][col] for i in range(length))
        clue = cols[col]

        # 這行不能填入黑色區塊
        if clue == [0]:
            return "#" not in line

        blocks = []
        cnt = 0

        # 計數本行有幾個黑色block
        for ch in line:
            if ch == "#":
                cnt += 1
            elif cnt:
                blocks.append(cnt)
                cnt = 0

        # 最後一個字也是'#'
        if cnt:
            blocks.append(cnt)

        # open_len表示目前還沒填完的黑色區塊長度
        # completed表示填完了幾個黑色區塊
        if line and line[-1] == "#":
            open_len = blocks[-1]
            completed = blocks[:-1]
        else:
            open_len = 0
            completed = blocks

        q = len(completed)

        # 填超過clue允許的區塊量
        if q > len(clue):
            return False

        for i in range(q):
            # 如果長度不相符合，則不行
            if completed[i] != clue[i]:
                return False

        # 還可以填的row數量
        remaining_rows = n - length

        # 如果已經填完所有clue允許的黑色區塊量，則不能有還open的黑色區塊
        if q == len(clue):
            return open_len == 0

        if open_len:
            # open_len必須小於後一個clue要求的黑色區塊量
            if open_len > clue[q]:
                return False

            # 還需要填入幾個黑色格子
            need = clue[q] - open_len

            # 如果q不是最後一個黑色區塊，則need必須至少保留可以填入的格子數量爲
            # 1. 在q之後的clue要求的格子數
            # 2. 每個clue之間至少有一個間隔
            if q + 1 < len(clue):
                rest = clue[q + 1 :]
                need += 1 + sum(rest) + (len(rest) - 1)

            # 至少有need個
            return need <= remaining_rows
        else:
            # 最後一個字是'.'，必須至少留下後面的q（含）的clue要求的黑色格子數量和每個黑色區塊至少一個的間隔
            rest = clue[q:]
            need = sum(rest) + (len(rest) - 1)
            return need <= remaining_rows

    def dfs(row):
        if row == n:
            return True

        # 檢查candidates[row]爲row這行的符合clue的row
        # 檢查它們是否符合col的約束
        for line in candidates[row]:
            # 加入這個line
            grid.append(line)

            # 看是否合法
            ok = True
            for col in range(m):
                if not valid(col, row):
                    ok = False
                    break

            if ok and dfs(row + 1):
                return True

            # 回溯
            grid.pop()

        return False

    if dfs(0):
        print("\n".join(grid))


solve()
