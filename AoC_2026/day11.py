acc = 2026
with open("inputs/day11.txt", "r", encoding="utf-8") as file:
    for line in file:
        if "if" in line:
            [_, _, left, op, right, _, _, cond_operator, compare] = line.split(" ")

            if left == "acc":
                left = acc
                right = int(right)
            else:
                left = int(left)
                right = acc

            match (op, cond_operator):
                case ("+", "<"):
                    if acc < int(compare):
                        acc = left + right
                case ("+", ">"):
                    if acc > int(compare):
                        acc = left + right
                case ("-", "<"):
                    if acc < int(compare):
                        acc = left - right
                case ("-", ">"):
                    if acc > int(compare):
                        acc = left - right
        else:
            [_, _, left, op, right] = line.split(" ")

            if left == "acc":
                left = acc
                right = int(right)
            else:
                left = int(left)
                right = acc

            match op:
                case "+":
                    acc = left + right
                case "-":
                    acc = left - right


print(f"Part 1: {acc}")
# print(f"Part 2: {part2}")
