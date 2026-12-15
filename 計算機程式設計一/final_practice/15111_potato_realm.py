class GameManager:
    def __init__(self, dice_rolls, map_cost, map_coin):
        self.__dice_rolls = dice_rolls
        self.__map_cost = map_cost
        self.__map_coin = map_coin

    def get_total_turns(self):
        return len(self.__dice_rolls)

    def roll_dice(self, i):
        return self.__dice_rolls[i - 1]

    def cost_to_walk(self, i, steps):
        return steps + self.__map_cost[i - 1]

    def gain_after_walk(self, i, steps):
        return self.__map_coin[i - 1] - steps


class Player:
    def __init__(self, max_stamina):
        self.max_stamina = max_stamina

    def play(self, gm: "GameManager") -> int:  # TODO
        """
        Methods that can help you:
            - get totol number of turns by:
                gm.get_total_turns()

            - get dice roll of i-th turn (1-indexed)
                gm.roll_dice(i)

            - get the cost to walk i-th dice rolls' steps
                gm.cost_to_walk(i, steps)

            - get the gain to walk i-th dice rolls' steps
                gm.gain_after_walk(now_pos, steps)

        Return:
            an integer representing the maxinum number of coins you can collect after all dice rolls
        """
        # dp[turn][available_weight]
        dp = [[0] * (self.max_stamina + 1) for _ in range(gm.get_total_turns() + 1)]
        for i in range(1, gm.get_total_turns() + 1):
            steps = gm.roll_dice(i)
            cost = gm.cost_to_walk(i, steps)
            gain = gm.gain_after_walk(i, steps)
            for w in range(self.max_stamina + 1):
                if w - cost < 0:
                    dp[i][w] = dp[i - 1][w]
                else:
                    dp[i][w] = max(dp[i - 1][w], dp[i - 1][w - cost] + gain)

        return dp[gm.get_total_turns()][self.max_stamina]


exec(input())
