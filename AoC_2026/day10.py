from collections import deque
from functools import cache
from heapq import heapify, heappop, heappush
from math import prod

regions = []


@cache
def solve_robot(index, robot):
    queue = deque()
    queue.append((robot, 0))
    visited = set()

    while len(queue) != 0:
        ((row, col), length) = queue.popleft()

        if (row, col) in visited:
            continue
        else:
            visited.add((row, col))

        if regions[index][row][col] == "#":
            continue
        if regions[index][row][col] == "S":
            return length

        queue.append(((row - 1, col), length + 1))
        queue.append(((row + 1, col), length + 1))
        queue.append(((row, col - 1), length + 1))
        queue.append(((row, col + 1), length + 1))

    raise RuntimeError(f"no shelter reachable from {robot}")


def solve_region(index):
    robots = []
    for row in range(len(regions[index])):
        for col in range(len(regions[index][row])):
            if regions[index][row][col] == "@":
                robots.append((row, col))

    return sum([solve_robot(index, robot) for robot in robots])


def check_finish(index, robots):
    for row, col in robots:
        if regions[index][row][col] != "S":
            return False
    return True


def move_robots(index, robots, delta_x, delta_y):
    new_robots = []
    for row, col in robots:
        if regions[index][row + delta_x][col + delta_y] != "#":
            new_robots.append((row + delta_x, col + delta_y))
        else:
            new_robots.append((row, col))
    return tuple(new_robots)


def heuristic(index, robots):
    h = 0
    for i in range(len(robots)):
        h = max(h, solve_robot(index, robots[i]))
    return h


def solve_robots(index, robot_starts):
    queue = []
    heapify(queue)
    heappush(queue, (heuristic(index, robot_starts), 0, robot_starts))
    visited = set()

    while len(queue) != 0:
        (_, length, robots) = heappop(queue)

        if robots in visited:
            continue
        else:
            visited.add(robots)

        if check_finish(index, robots):
            return length

        h = heuristic(index, robots)
        length += 1
        heappush(queue, (length + h, length, move_robots(index, robots, 1, 0)))
        heappush(queue, (length + h, length, move_robots(index, robots, -1, 0)))
        heappush(queue, (length + h, length, move_robots(index, robots, 0, 1)))
        heappush(queue, (length + h, length, move_robots(index, robots, 0, -1)))

    raise RuntimeError(f"At least one shelter unreachable from {robot_starts}")


def solve_region_broadcast(index):
    robots = []
    for row in range(len(regions[index])):
        for col in range(len(regions[index][row])):
            if regions[index][row][col] == "@":
                robots.append((row, col))

    return solve_robots(index, tuple(robots))


def run(text):
    current_region = []
    for line in text.splitlines():
        line = line.strip()
        if line == "":
            regions.append(current_region)
            current_region = []
        else:
            current_region.append(list(line.strip()))
    regions.append(current_region)

    part1 = prod([solve_region(i) for i in range(len(regions))])
    part2 = prod([solve_region_broadcast(i) for i in range(len(regions))])
    return part1, part2
