def instructions_valid(instructions, barcode):
    inst_index = 0

    for color in barcode:
        if instructions[inst_index] == "?":
            instructions[inst_index] = color
        else:
            if color != "?" and instructions[inst_index] != color:
                return False

        inst_index = (inst_index + 1) % len(instructions)

    return True


def solve_barcode(barcode):
    for substring_length in range(1, len(barcode)):
        if instructions_valid(list(barcode[0:substring_length]), barcode):
            return substring_length
    return len(barcode)


part1 = 0
part2_barcode = ""

with open("inputs/day4.txt", "r", encoding="utf-8") as file:
    for line in file:
        part1 += solve_barcode(line.strip())
        part2_barcode += line.strip()

part2 = solve_barcode(part2_barcode)

print("Part 1: " + str(part1))
print("Part 2: " + str(part2))
