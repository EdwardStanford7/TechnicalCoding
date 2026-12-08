from functools import cache


# Three types of instructions
# "AT" X Y
# "OFFSET" X Y VAR
# "BETWEEN" VAR VAR
def parse_instruction(instruction):
    (name, _, rest) = instruction.split(" ", 2)

    parsed = None
    if "at" in rest:
        (_, coord) = rest.split(" ")
        parsed = ["AT"] + (list(map(int, coord.split(","))))
    elif "from" in rest:
        (coord, _, var) = rest.split(" ")
        parsed = ["OFFSET"] + (list(map(int, coord.split(",")))) + [var]
    else:
        (_, var1, _, var2) = rest.split(" ")
        parsed = ["BETWEEN"] + [var1, var2]

    return (name, parsed)


instructions = {}
with open("inputs/day7.txt", "r", encoding="utf-8") as file:
    for line in file:
        (name, instruction) = parse_instruction(line.strip())
        instructions[name] = instruction


@cache
def solve_instruction(name):
    instruction = instructions[name]

    if instruction[0] == "AT":
        return (instruction[1], instruction[2])
    elif instruction[0] == "OFFSET":
        x = instruction[1]
        y = instruction[2]
        (other_x, other_y) = solve_instruction(instruction[3])
        return (x + other_x, y + other_y)
    else:  # Instruction is "BETWEEN"
        (x1, y1) = solve_instruction(instruction[1])
        (x2, y2) = solve_instruction(instruction[2])
        return ((x1 + x2) // 2, (y1 + y2) // 2)


part1 = solve_instruction("SHOVEL")

print(f"Part 1: {part1}")
# print(f"Part 2: {part2}")
