from collections import defaultdict
from math import prod

ids = defaultdict(int)

with open("inputs/day1.txt", "r", encoding="utf-8") as file:
    for line in file:
        ids[int(line.strip())] += 1

id_counts = list(ids.items())
part1 = sorted(id_counts, key=lambda elem: elem[1], reverse=True)
part2 = sorted(id_counts, key=lambda elem: elem[1], reverse=False)

print("Part 1: " + str(prod([id for id, count in part1[0:3]])))
print("Part 2: " + str(prod([id for id, count in part2[0:3]])))
