from collections import defaultdict
from math import prod


def run(text):
    ids = defaultdict(int)

    for line in text.splitlines():
        ids[int(line.strip())] += 1

    id_counts = list(ids.items())
    part1_counts = sorted(id_counts, key=lambda elem: elem[1], reverse=True)
    part2_counts = sorted(id_counts, key=lambda elem: elem[1], reverse=False)

    part1 = prod([id for id, count in part1_counts[0:3]])
    part2 = prod([id for id, count in part2_counts[0:3]])
    return part1, part2
