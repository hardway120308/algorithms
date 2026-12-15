from bisect import bisect_left, bisect_right


class Box:
    def __init__(self, val: list) -> None:
        self.data = []
        for x in val:
            self.add(x)

    def add(self, value) -> None:
        if isinstance(value, list):
            for x in value:
                self.add(x)
        else:
            self.data.append(value)

    def pop(self):
        self.data.pop()

    @property
    def size(self):
        return len(self.data)

    def __repr__(self) -> str:
        S = ", ".join(map(str, self.data))
        return "[" + S + "]"


class SortedBox(Box):
    def add(self, value) -> None:
        if isinstance(value, list):
            for x in value:
                self.add(x)
        elif isinstance(value, int):
            position = bisect_right(self.data, value)
            self.data.insert(position, value)
        else:
            return

    def __repr__(self) -> str:
        S = ", ".join(map(str, self.data))
        return "(" + S + ")"


t = int(input())
for _ in range(t):
    exec(input())
