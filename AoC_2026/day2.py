with open("inputs/day2.txt", "r", encoding="utf-8") as file:
    program = file.read().strip()

distance = lambda a, b: ("roygbv".index(b) - "roygbv".index(a) - 1) % 6 + 1

part1_distance = 0
current = "r"
for next in program:
    part1_distance += distance(current, next)
    current = next

part2_distance = len(program) * 6 - 5

print("Part 1: " + str(part1_distance))
print("Part 1: " + str(part2_distance))
