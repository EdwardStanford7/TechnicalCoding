from math import sqrt

from z3 import And, Int, Or, Solver, sat


class LightDict(dict):
    def __missing__(self, key):
        value = (Int(f"light{key}_x"), Int(f"light{key}_y"))
        self[key] = value
        return value


lights = LightDict()
s = Solver()


with open("inputs/day6.txt", "r", encoding="utf-8") as file:
    for line in file:
        [src, dests] = line.strip().split("-")
        src = int(src)

        dests = dests.split(",")

        for dest in dests:
            dest = int(dest)

            x1 = lights[src][0]
            x2 = lights[dest][0]
            y1 = lights[src][1]
            y2 = lights[dest][1]

            s.add(
                Or(
                    And(Or(x1 == x2 + 1, x1 == x2 - 1), y1 == y2),
                    And(Or(y1 == y2 + 1, y1 == y2 - 1), x1 == x2),
                )
            )


grid_dim = int(sqrt(len(lights)))

for light1 in lights.values():
    x1 = light1[0]
    y1 = light1[1]

    for light2 in lights.values():
        if light1 == light2:
            continue

        x2 = light2[0]
        y2 = light2[1]

        s.add(
            Or(
                x1 != x2,
                y1 != y2,
            )
        )

    s.add(And(x1 >= 0, x1 < grid_dim))
    s.add(And(y1 >= 0, y1 < grid_dim))


grid_mid = grid_dim // 2

assert s.check() == sat
model = s.model()

for i, (x, y) in lights.items():
    if model[x] == grid_mid and model[y] == grid_mid:
        print("Part 1: " + str(i))


# print("Part 2: " + str(part2))
