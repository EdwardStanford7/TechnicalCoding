from collections import deque
from math import prod
from sys import exit

regions = []
with open("inputs/day10.txt", "r", encoding="utf-8") as file:
    # input_grid = [list(line.strip()) for line in file]
    current_region = []
    for line in file:
        line = line.strip()
        if line == "":
            regions.append(current_region)
            current_region = []
        else:
            current_region.append(list(line.strip()))
regions.append(current_region)


def print_region(region):
    for line in region:
        print("".join(line))


def print_regions(regions):
    for region in regions:
        print()
        print(region)


def solve_robot(region, robot_loc):
    queue = deque()
    queue.append((robot_loc, ""))
    visited = set()

    while len(queue) != 0:
        ((row, col), current_path) = queue.popleft()

        if (row, col) in visited:
            continue
        else:
            visited.add((row, col))

        if region[row][col] == "#":
            continue
        if region[row][col] == "S":
            return current_path

        queue.append(((row - 1, col), current_path + "U"))
        queue.append(((row + 1, col), current_path + "D"))
        queue.append(((row, col - 1), current_path + "L"))
        queue.append(((row, col + 1), current_path + "R"))

    print("PANIC")
    exit()


def solve_region(region):
    robots = []
    # shelters = []
    for row in range(len(region)):
        for col in range(len(region[row])):
            if region[row][col] == "@":
                robots.append((row, col))
            # elif region[row][col] == "S":
            #     shelters.append((row, col))

    # total_length = 0
    # for robot in robots:
    #     paths.append(solve_robot(region, robot, shelters))
    # print(f"All paths: {paths}")

    return sum([len(solve_robot(region, robot)) for robot in robots])

    # best_paths = solve_best_paths(paths)
    # return sum([len(path) for path in best_paths])


# [solve_region(region) for region in regions]

part1 = prod([solve_region(region) for region in regions])

print(f"Part 1: {part1}")
# print(f"Part 2: {part2}")
