# Three types of instructions
# "AT" X Y
# "OFFSET" X Y VAR
# "BETWEEN" VAR VAR

# A is at 10606,13707
# B is +17,-161 from A
# C is -91,+60 from D
# E is at 10379,13888
# G is +0,-0 from H
# SHOVEL is between F and C
# F is at 9960,13817
# D is between E and B


def parse_instruction(instruction):
    (name, _, rest) = instruction.split(" ", 2)
    print(rest)

    return (name, rest)


instructions = dict()

with open("inputs/day7.txt", "r", encoding="utf-8") as file:
    for line in file:
        (name, instruction) = parse_instruction(line.strip())
        instructions[name] = instruction
