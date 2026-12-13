def run(text):
    program = text.strip()

    distance = lambda a, b: ("roygbv".index(b) - "roygbv".index(a) - 1) % 6 + 1

    part1 = 0
    current = "r"
    for next in program:
        part1 += distance(current, next)
        current = next

    part2 = len(program) * 6 - 5
    return part1, part2
