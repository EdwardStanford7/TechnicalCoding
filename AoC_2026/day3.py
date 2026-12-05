with open("inputs/day3.txt", "r", encoding="utf-8") as file:
    tree_grid = [list(line.strip()) for line in file]

part1 = 0
for i in range(len(tree_grid)):
    for j in range(len(tree_grid[i])):
        if tree_grid[i][j] == "#":
            for extra in range(1, len(tree_grid) - max(i, j)):
                if (
                    tree_grid[i + extra][j] == "#"
                    and tree_grid[i][j + extra] == "#"
                    and tree_grid[i + extra][j + extra] == "#"
                ):
                    # print(f"{i}, {j}, {extra}")
                    part1 += 1

part2 = 0
for i in range(len(tree_grid)):
    for j in range(len(tree_grid[i])):
        for square_size in range(1, len(tree_grid) - max(i, j)):
            for rotation in range(square_size):
                corner1 = (i, j + rotation)
                corner2 = (i + rotation, j + square_size)
                corner3 = (i + square_size - rotation, j)
                corner4 = (i + square_size, j + square_size - rotation)
                if (
                    tree_grid[corner1[0]][corner1[1]] == "#"
                    and tree_grid[corner2[0]][corner2[1]] == "#"
                    and tree_grid[corner3[0]][corner3[1]] == "#"
                    and tree_grid[corner4[0]][corner4[1]] == "#"
                ):
                    part2 += 1

print("Part 1: " + str(part1))
print("Part 2: " + str(part2))
