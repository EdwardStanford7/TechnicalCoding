from collections import defaultdict
from math import prod

ids = defaultdict(int)

with open("inputs/day1.txt", "r", encoding="utf-8") as file:
    for line in file:
        ids[int(line.strip())] += 1

id_counts = list(ids.items())
part1_counts = sorted(id_counts, key=lambda elem: elem[1], reverse=True)
part2_counts = sorted(id_counts, key=lambda elem: elem[1], reverse=False)

part1 = prod([id for id, count in part1_counts[0:3]])
part2 = prod([id for id, count in part2_counts[0:3]])

print(f"Part 1: {part1}")
print(f"Part 2: {part2}")
