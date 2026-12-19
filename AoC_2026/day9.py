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
    modified = []

    queue = deque()
    for row in range(len(grid)):
        for col in range(len(grid[row])):
            if update_one_trace(row, col, grid):
                queue.append((row, max(col - 1, 0)))
                queue.append((row, min(col + 1, len(grid[row]) - 1)))
                queue.append((max(row - 1, 0), col))
                queue.append((min(row + 1, len(grid) - 1), col))
                modified.append((row, col))

    while len(queue) != 0:
        row, col = queue.popleft()
        if update_one_trace(row, col, grid):
            queue.append((row, max(col - 1, 0)))
            queue.append((row, min(col + 1, len(grid[row]) - 1)))
            queue.append((max(row - 1, 0), col))
            queue.append((min(row + 1, len(grid) - 1), col))
            modified.append((row, col))

    return modified


# Return 1 for valid, -1 definitely not valid (found small loop), 0 for unknown
def check_loop(grid, num_blocked, start_position):
    (row, col) = start_position
    match grid[row][col]:
        case "#" | ".":
            return 0
        # (row, col, prev_direction)
        case "|" | "7" | "F":
            next = (row, col, "S")
        case "-" | "J":
            next = (row, col, "W")
        case _:  # "L"
            next = (row, col, "E")

    visited = set()
    while next not in visited:
        visited.add(next)

        if (
            next[0] < 0
            or next[0] >= len(grid)
            or next[1] < 0
            or next[1] > len(grid[next[0]])
        ):
            return -1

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
                | ("#", "N")
                | ("#", "E")
                | ("#", "S")
                | ("#", "W")
            ):
                return -1

            case (".", "N") | (".", "E") | (".", "S") | (".", "W"):
                return 0

            case ("|", "N") | ("F", "E") | ("7", "W"):
                next = (next[0] + 1, next[1], "N")
            case ("-", "E") | ("7", "S") | ("J", "N"):
                next = (next[0], next[1] - 1, "E")
            case ("|", "S") | ("L", "E") | ("J", "W"):
                next = (next[0] - 1, next[1], "S")
            case ("-", "W") | ("F", "S") | ("L", "N"):
                next = (next[0], next[1] + 1, "W")

    if len(visited) == len(grid) * len(grid[0]) - num_blocked:
        return 1
    return -1


def find_nucleation_site(grid):
    for row in range(len(grid)):
        for col in range(len(grid[0])):
            if grid[row][col] == ".":
                left = check_left_trace(row, col, grid)
                right = check_right_trace(row, col, grid)
                above = check_above_trace(row, col, grid)
                below = check_below_trace(row, col, grid)

                if left == 1 and right == -1:
                    return (row, col, "7", "J")
                if left == 1 and above == -1:
                    return (row, col, "7", "-")
                if left == 1 and below == -1:
                    return (row, col, "-", "J")

                if right == 1 and left == -1:
                    return (row, col, "L", "F")
                if right == 1 and above == -1:
                    return (row, col, "_", "F")
                if right == 1 and below == -1:
                    return (row, col, "_", "L")

                if above == 1 and left == -1:
                    return (row, col, "|", "L")
                if above == 1 and right == -1:
                    return (row, col, "|", "J")
                if above == 1 and below == -1:
                    return (row, col, "L", "J")

                if below == 1 and left == -1:
                    return (row, col, "|", "F")
                if below == 1 and right == -1:
                    return (row, col, "7", "|")
                if below == 1 and above == -1:
                    return (row, col, "7", "F")

    return None


def undo_state(grid, modified):
    for row, col in modified:
        grid[row][col] = "."


def full_solve(grid, num_blocked):
    def recursive_solve(nucleation_site, depth):
        print(depth)

        if nucleation_site is None:
            return False

        (row, col, first_option, second_option) = nucleation_site

        grid[row][col] = first_option
        modified = simple_solve(grid)
        modified.append((row, col))

        # Short circuit if we just created any small self contained loops
        # valid = True
        for changed_row, changed_col in modified:
            result = check_loop(grid, num_blocked, (changed_row, changed_col))
            # if result == -1:
            #     valid = False
            if result == 1:
                return True

        if recursive_solve(find_nucleation_site(grid), depth + 1):
            return True
        undo_state(grid, modified)

        grid[row][col] = second_option
        modified = simple_solve(grid)
        modified.append((row, col))

        # Short circuit if we just created any small self contained loops
        # valid = True
        for changed_row, changed_col in modified:
            result = check_loop(grid, num_blocked, (changed_row, changed_col))
            # if result == -1:
            #     valid = False
            if result == 1:
                return True

        if recursive_solve(find_nucleation_site(grid), depth + 1):
            return True
        undo_state(grid, modified)

        return False

    return recursive_solve(find_nucleation_site(grid), 0)


def print_grid(grid):
    for line in grid:
        print("".join(line))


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
