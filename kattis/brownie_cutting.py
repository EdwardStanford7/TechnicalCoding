import sys

sys.setrecursionlimit(200000)
sys.set_int_max_str_digits(0)


def area2(a, b, c):
    return abs((b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]))


def distance_squared(a, b):
    return (a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2


def diameter_pairs(polygon):
    n = len(polygon)
    j = 1
    best_distance_squared = -1
    best_pairs = set()

    def consider(i, k):
        nonlocal best_distance_squared, best_pairs

        if i == k:
            return

        pair = (min(i, k), max(i, k))
        dist2 = distance_squared(polygon[i], polygon[k])

        if dist2 > best_distance_squared:
            best_distance_squared = dist2
            best_pairs = {pair}
        elif dist2 == best_distance_squared:
            best_pairs.add(pair)

    for i in range(n):
        next_i = (i + 1) % n

        while area2(
            polygon[i],
            polygon[next_i],
            polygon[(j + 1) % n],
        ) > area2(
            polygon[i],
            polygon[next_i],
            polygon[j],
        ):
            j = (j + 1) % n

        consider(i, j)
        consider(next_i, j)

        next_j = (j + 1) % n
        if area2(
            polygon[i],
            polygon[next_i],
            polygon[next_j],
        ) == area2(
            polygon[i],
            polygon[next_i],
            polygon[j],
        ):
            consider(i, next_j)
            consider(next_i, next_j)

    return best_distance_squared, best_pairs


def is_adjacent(i, j, n):
    return (i - j) % n == 1 or (j - i) % n == 1


n, minimum_perimeter = map(int, input().split())
polygon = [tuple(map(int, input().split())) for _ in range(n)]

if minimum_perimeter == 0:
    print(0)
    sys.exit()

diameter_squared, pairs = diameter_pairs(polygon)
valid_diameter_cuts = sum(not is_adjacent(i, j, n) for i, j in pairs)
target_squared = minimum_perimeter * minimum_perimeter

low = 0
high = 1

while 4 * high * high * diameter_squared < target_squared:
    high *= 2

while low + 1 < high:
    mid = (low + high) // 2

    if 4 * mid * mid * diameter_squared >= target_squared:
        high = mid
    else:
        low = mid

answer = high

if 4 * answer * answer * diameter_squared == target_squared:
    if valid_diameter_cuts < answer:
        answer += 1

print(answer)
