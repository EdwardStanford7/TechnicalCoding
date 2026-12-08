from z3 import Real, Solver, sat

s = Solver()
with open("inputs/day7.txt", "r", encoding="utf-8") as file:
    for line in file:
        (name, _, rest) = line.split(" ", 2)
        name = name.strip()
        if "at" in rest:
            (_, coord) = rest.split(" ")
            (x, y) = list(map(int, coord.split(",")))
            s.add(Real(f"{name}x") == x)
            s.add(Real(f"{name}y") == y)
        elif "from" in rest:
            (coord, _, var) = rest.split(" ")
            var = var.strip()
            (x, y) = list(map(int, coord.split(",")))
            s.add(Real(f"{name}x") == Real(f"{var}x") + x)
            s.add(Real(f"{name}y") == Real(f"{var}y") + y)
        else:
            (_, var1, _, var2) = rest.split(" ")
            var1 = var1.strip()
            var2 = var2.strip()
            s.add(2 * Real(f"{name}x") == Real(f"{var1}x") + Real(f"{var2}x"))
            s.add(2 * Real(f"{name}y") == Real(f"{var1}y") + Real(f"{var2}y"))

assert s.check() == sat
model = s.model()

part1 = (model[Real("SHOVELx")], model[Real("SHOVELy")])
part2 = (model[Real("Xx")], model[Real("Xy")])

print(f"Part 1: {part1}")
print(f"Part 2: {part2}")
