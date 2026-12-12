from functools import reduce

program = []
with open("inputs/day11.txt", "r", encoding="utf-8") as file:
    for line in file:
        if "if" in line:
            [_, _, left, op, right, _, _, cond_operator, compare] = line.split(" ")
            match (op, cond_operator):
                case ("+", "<"):
                    program.append(
                        lambda acc, right=right, compare=compare: (
                            (acc + int(right)) if acc < int(compare) else (acc)
                        )
                    )
                case ("+", ">"):
                    program.append(
                        lambda acc, right=right, compare=compare: (
                            (acc + int(right)) if acc > int(compare) else (acc)
                        )
                    )
                case ("-", "<"):
                    program.append(
                        lambda acc, left=left, compare=compare: (
                            (int(left) - acc) if acc < int(compare) else (acc)
                        )
                    )
                case ("-", ">"):
                    program.append(
                        lambda acc, left=left, compare=compare: (
                            (int(left) - acc) if acc > int(compare) else (acc)
                        )
                    )
        else:
            [_, _, left, op, right] = line.split(" ")
            match op:
                case "+":
                    program.append(lambda acc, right=right: acc + int(right))
                case "-":
                    program.append(lambda acc, left=left: int(left) - acc)


def evaluate_program(input):
    return reduce(lambda acc, inst: inst(acc), program, input)


part1 = evaluate_program(2026)

part2 = 0
for id in range(10000):
    if evaluate_program(id) == 2026:
        part2 += 1

print(f"Part 1: {part1}")
print(f"Part 2: {part2}")
