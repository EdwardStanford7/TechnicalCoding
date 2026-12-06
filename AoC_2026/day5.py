# I can't be bothered to generalize this solution to any set of instructions because python is actually just bad.
# [bksp] [9] [oct] [*6] [8] [/2] [*7] [1->9] [0->5]

buttons = [
    lambda x: x // 10,
    lambda x: x * 10 + 9,
    lambda x: int(oct(x)[2:]),
    lambda x: x * 6,
    lambda x: x * 10 + 8,
    lambda x: x // 2,
    lambda x: x * 7,
    lambda x: int(str(x).replace("1", "9")),
    lambda x: int(str(x).replace("0", "5")),
]


def calculate_permutations(reachable_numbers, depth, target):
    if depth > target:
        return reachable_numbers

    reachable_numbers.append(set())
    for number in reachable_numbers[depth - 1]:
        for button in buttons:
            new_number = button(number)
            reachable_numbers[depth].add(number if new_number > 9999 else new_number)

    return calculate_permutations(reachable_numbers, depth + 1, target)


part1 = sum(set().union(*calculate_permutations([{0}], 1, 3)))
# Empirically tested more and more depths until the number stopped changing. From 12+ it was always the same
part2 = sum(set().union(*calculate_permutations([{0}], 1, 12)))

print("Part 1: " + str(part1))
print("Part 2: " + str(part2))
