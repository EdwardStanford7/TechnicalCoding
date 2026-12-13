from collections import defaultdict, deque
from math import sqrt


def run(text):
    graph = defaultdict(set)
    for line in text.splitlines():
        [src, dests] = line.strip().split("-")
        src = int(src)
        dests = dests.split(",")
        for dest in dests:
            dest = int(dest)
            graph[src].add(dest)
            graph[dest].add(src)

    grid_dim = int(sqrt(len(graph)))
    grid_mid = grid_dim // 2
    grid = [[0 for _ in range(grid_dim)] for _ in range(grid_dim)]

    corner = 0
    for src, dests in graph.items():
        if len(dests) == 2:
            corner = src
            break

    queue = deque()
    queue.append((1, 0))
    queue.append((0, 1))
    grid[0][0] = corner
    used = {corner}

    x1, y1 = None, None
    x2, y2 = None, None
    x3, y3 = None, None
    x2026, y2026 = None, None

    while len(queue) != 0:
        x, y = queue.popleft()
        if x >= grid_dim or y >= grid_dim or grid[x][y] != 0:
            continue

        possibilities = None
        if x > 0:
            if y > 0:
                possibilities = graph[grid[x][y - 1]].intersection(graph[grid[x - 1][y]])
            else:
                possibilities = graph[grid[x - 1][y]]
        elif y > 0:
            possibilities = graph[grid[x][y - 1]]
        else:
            raise RuntimeError("cannot determine neighbors for the grid origin")

        possibilities -= used
        element = possibilities.pop()
        grid[x][y] = element
        used.add(element)

        if element == 1:
            (x1, y1) = (x, y)
        if element == 2:
            (x2, y2) = (x, y)
        if element == 3:
            (x3, y3) = (x, y)
        if element == 2026:
            (x2026, y2026) = (x, y)

        if x > y:
            queue.append((x, y + 1))
            queue.append((x + 1, y))
        else:
            queue.append((x + 1, y))
            queue.append((x, y + 1))

    part1 = grid[grid_mid][grid_mid]

    orientations = [
        lambda x, y: (x, y),
        lambda x, y: (x, -y),
        lambda x, y: (-x, y),
        lambda x, y: (-x, -y),
        lambda x, y: (y, x),
        lambda x, y: (-y, x),
        lambda x, y: (y, -x),
        lambda x, y: (-y, -x),
    ]

    part2 = None

    for orientation in orientations:
        new_x1, new_y1 = orientation(x1, y1)
        new_x2, new_y2 = orientation(x2, y2)
        new_x3, new_y3 = orientation(x3, y3)

        if new_x2 < new_x1 < new_x3 and new_y1 < new_y3 < new_y2:
            mov_x = 47 - new_x1
            mov_y = 30 - new_y1

            new_x2026, new_y2026 = orientation(x2026, y2026)
            part2 = (new_x2026 + mov_x, new_y2026 + mov_y)
    return part1, part2
