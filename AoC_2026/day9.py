from collections import deque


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


def simple_solve(grid):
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


def check_loop(grid, num_blocked):
    # Always start in top left and then move right
    num_visited = 1
    # (row, col, prev_dir)
    next = (0, 1, "W")
    while next != (0, 0, "S"):
        num_visited += 1

        if (
            next[0] < 0
            or next[0] >= len(grid)
            or next[1] < 0
            or next[1] > len(grid[next[0]])
        ):
            return False

        match (grid[next[0]][next[1]], next[2]):
            case (
                ("|", "E")
                | ("|", "W")
                | ("-", "N")
                | ("-", "S")
                | ("F", "N")
                | ("F", "W")
                | ("7", "N")
                | ("7", "E")
                | ("L", "S")
                | ("L", "W")
                | ("J", "E")
                | ("J", "S")
            ):
                return False

            case ("|", "N") | ("F", "E") | ("7", "W"):
                next = (next[0] + 1, next[1], "N")

            case ("-", "E") | ("7", "S") | ("J", "N"):
                next = (next[0], next[1] - 1, "E")

            case ("|", "S") | ("L", "E") | ("J", "W"):
                next = (next[0] - 1, next[1], "S")

            case ("-", "W") | ("F", "S") | ("L", "N"):
                next = (next[0], next[1] + 1, "W")
            case _:
                return False

    return num_visited == len(grid) * len(grid[0]) - num_blocked


def full_solve(grid, num_blocked):
    copy = [["."] * len(grid[0]) for _ in range(len(grid))]

    for row in range(len(grid)):
        for col in range(len(grid[row])):
            if grid[row][col] == ".":
                for trace in ["|", "-", "F", "7", "L", "J"]:
                    for i, list_row in enumerate(grid):
                        copy[i][:] = list_row

                    copy[row][col] = trace

                    simple_solve(copy)

                    if check_loop(copy, num_blocked):
                        grid = copy
                        return


def run(text):
    grid = [list(line.strip()) for line in text.splitlines()]
    num_blocked = sum(
        [sum([(1 if trace == "#" else 0) for trace in line]) for line in grid]
    )

    simple_solve(grid)
    part1 = score_grid(grid)
    full_solve(grid, num_blocked)
    part2 = score_grid(grid)
    return part1, part2
