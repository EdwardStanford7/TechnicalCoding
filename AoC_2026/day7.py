from z3 import Int, Solver, sat

s = Solver()
with open("inputs/day7.txt", "r", encoding="utf-8") as file:
    for line in file:
        (name, _, rest) = line.split(" ", 2)
        name = name.strip()
        if "at" in rest:
            (_, coord) = rest.split(" ")
            (x, y) = list(map(int, coord.split(",")))
            s.add(Int(f"{name}x") == x)
            s.add(Int(f"{name}y") == y)
        elif "from" in rest:
            (coord, _, var) = rest.split(" ")
            var = var.strip()
            (x, y) = list(map(int, coord.split(",")))
            s.add(Int(f"{name}x") == Int(f"{var}x") + x)
            s.add(Int(f"{name}y") == Int(f"{var}y") + y)
        else:
            (_, var1, _, var2) = rest.split(" ")
            var1 = var1.strip()
            var2 = var2.strip()
            s.add(2 * Int(f"{name}x") == Int(f"{var1}x") + Int(f"{var2}x"))
            s.add(2 * Int(f"{name}y") == Int(f"{var1}y") + Int(f"{var2}y"))

assert s.check() == sat
model = s.model()

part1 = (model[Int("SHOVELx")], model[Int("SHOVELy")])

print(f"Part 1: {part1}")
# print(f"Part 2: {}")
