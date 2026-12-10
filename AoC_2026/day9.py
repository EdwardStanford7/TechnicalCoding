from collections import deque

with open("inputs/day9.txt", "r", encoding="utf-8") as file:
    grid = [list(line.strip()) for line in file]


def print_grid(grid):
    for line in grid:
        print("".join(line))


# -1 for blocked, 1 for connected, 0 for unknown
def check_left_trace(row, col, grid):
    if (
        col == 0
        or grid[row][col - 1] == "#"
        or grid[row][col - 1] == "|"
        or grid[row][col - 1] == "7"
        or grid[row][col - 1] == "J"
    ):
        return -1
    if (
        grid[row][col - 1] == "-"
        or grid[row][col - 1] == "F"
        or grid[row][col - 1] == "L"
    ):
        return 1
    return 0


def check_right_trace(row, col, grid):
    if (
        col == len(grid[row]) - 1
        or grid[row][col + 1] == "#"
        or grid[row][col + 1] == "|"
        or grid[row][col + 1] == "F"
        or grid[row][col + 1] == "L"
    ):
        return -1
    if (
        grid[row][col + 1] == "-"
        or grid[row][col + 1] == "7"
        or grid[row][col + 1] == "J"
    ):
        return 1
    return 0


def check_above_trace(row, col, grid):
    if (
        row == 0
        or grid[row - 1][col] == "#"
        or grid[row - 1][col] == "-"
        or grid[row - 1][col] == "L"
        or grid[row - 1][col] == "J"
    ):
        return -1
    if (
        grid[row - 1][col] == "|"
        or grid[row - 1][col] == "F"
        or grid[row - 1][col] == "7"
    ):
        return 1
    return 0


def check_below_trace(row, col, grid):
    if (
        row == len(grid) - 1
        or grid[row + 1][col] == "#"
        or grid[row + 1][col] == "-"
        or grid[row + 1][col] == "F"
        or grid[row + 1][col] == "7"
    ):
        return -1
    if (
        grid[row + 1][col] == "|"
        or grid[row + 1][col] == "L"
        or grid[row + 1][col] == "J"
    ):
        return 1
    return 0


def update_one_trace(row, col, grid):
    if grid[row][col] != ".":
        return False

    left = check_left_trace(row, col, grid)
    right = check_right_trace(row, col, grid)
    above = check_above_trace(row, col, grid)
    below = check_below_trace(row, col, grid)

    if left == right == 1 or above == below == -1:
        grid[row][col] = "-"
        return True
    if left == right == -1 or above == below == 1:
        grid[row][col] = "|"
        return True
    if left == above == 1 or right == below == -1:
        grid[row][col] = "J"
        return True
    if left == above == -1 or right == below == 1:
        grid[row][col] = "F"
        return True
    if left == below == 1 or right == above == -1:
        grid[row][col] = "7"
        return True
    if left == below == -1 or right == above == 1:
        grid[row][col] = "L"
        return True

    return False


def score_trace(trace):
    match trace:
        case "|":
            return 2
        case "-":
            return 3
        case "F":
            return 5
        case "7":
            return 7
        case "L":
            return 11
        case "J":
            return 13
    return 0


def score_grid(grid):
    score = 0
    for row in range(len(grid)):
        for col in range(len(grid[row])):
            score += (1 + row + col * 1000) * score_trace(grid[row][col])
    return score


queue = deque()
for row in range(len(grid)):
    for col in range(len(grid[row])):
        if update_one_trace(row, col, grid):
            queue.append((row, max(col - 1, 0)))
            queue.append((row, min(col + 1, len(grid[row]) - 1)))
            queue.append((max(row - 1, 0), col))
            queue.append((min(row + 1, len(grid) - 1), col))

while len(queue) != 0:
    row, col = queue.popleft()
    if update_one_trace(row, col, grid):
        queue.append((row, max(col - 1, 0)))
        queue.append((row, min(col + 1, len(grid[row]) - 1)))
        queue.append((max(row - 1, 0), col))
        queue.append((min(row + 1, len(grid) - 1), col))

part1 = score_grid(grid)


print(f"Part 1: {part1}")
# print(f"Part 2: {part2}")
