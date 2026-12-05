from functools import cmp_to_key
from math import factorial
import sys

sys.setrecursionlimit(200000)
sys.set_int_max_str_digits(0)


def block_area(block):
    return block[0] * block[1]


def compare_block_area(block1, block2):
    return block_area(block1) - block_area(block2)


num_test_cases = int(input())

for _ in range(num_test_cases):
    num_blocks = int(input())
    blocks = [tuple(sorted(map(int, input().split()))) for _ in range(num_blocks)]

    # Sort blocks by area and filter if areas aren't same dimensions
    sorted_blocks = sorted(blocks, key=cmp_to_key(compare_block_area))
    can_stack_blocks = True

    block_types = dict()

    current_area = block_area(sorted_blocks[0])
    current_dims = sorted_blocks[0]
    block_types[current_dims] = 1

    for i in range(1, len(sorted_blocks)):
        if block_area(sorted_blocks[i]) == current_area:
            if current_dims != sorted_blocks[i]:
                can_stack_blocks = False
                break
            block_types[current_dims] += 1
        else:
            current_area = block_area(sorted_blocks[i])
            current_dims = sorted_blocks[i]
            block_types[sorted_blocks[i]] = 1

    if not can_stack_blocks:
        print("0")
        continue

    # Once we've confirmed that the areas are all the same dimensions, see if adjacent areas can properly stack on each other.
    total_combinations = 1
    prev_block_type = None
    first_iter = True  # I hate this shit
    for current_block_type in block_types:
        if first_iter:
            prev_block_type = current_block_type
            first_iter = False
            continue

        fits_standard_orientation = (
            prev_block_type[0] <= current_block_type[0]
            and prev_block_type[1] <= current_block_type[1]
        )
        fits_rotated_orientation = prev_block_type[1] <= current_block_type[0]
        square_block = prev_block_type[0] == prev_block_type[1]

        # If it can't fit in the standard orientation it definitely can't fit in the rotated orientation
        if not fits_standard_orientation:
            can_stack_blocks = False
            break

        ways_to_fit = (current_block_type[0] - prev_block_type[0] + 1) * (
            current_block_type[1] - prev_block_type[1] + 1
        )
        if fits_rotated_orientation and not square_block:
            ways_to_fit += (current_block_type[0] - prev_block_type[1] + 1) * (
                current_block_type[1] - prev_block_type[0] + 1
            )
        total_combinations *= ways_to_fit

        prev_block_type = current_block_type

    # If the last block (bottom of the stack) isn't square then it can be laid down two different ways
    if prev_block_type[0] != prev_block_type[1]:
        total_combinations *= 2

    if not can_stack_blocks:
        print("0")
        continue

    # Account for ways of stacking the same type blocks
    for current_block_type in block_types:
        total_combinations *= factorial(block_types[current_block_type])

    print(total_combinations % 998244353)
