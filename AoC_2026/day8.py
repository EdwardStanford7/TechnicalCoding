from functools import cache

seed = "hrcqnwdf"
length = 16
base = len(seed)


@cache
def get_n(target):
    n = 1
    while (n + 1) * n // 2 + base < target:
        n += 100000
    n -= 100000
    while (n + 1) * n // 2 + base < target:
        n += 1
    return n - 1


def solve_char(target):
    while target > base:
        n = get_n(target)
        offset = target - base - (n + 1) * n // 2
        target = 2 * n + 2 - offset
    return target


def run(text):
    start = 1454
    part1 = "".join(
        [seed[solve_char(target) - 1] for target in range(start, start + length)]
    )
    start += 100000000000000
    part2 = "".join(
        [seed[solve_char(target) - 1] for target in range(start, start + length)]
    )
    return part1, part2
