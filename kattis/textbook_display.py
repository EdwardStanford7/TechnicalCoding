from functools import cache
from math import gcd

num_books = int(input())
book_revenues = list(map(int, input().split()))


@cache
def coprime(num_1, num_2):
    return gcd(num_1, num_2) == 1


@cache
def coprime_with_all_used(index, used_indices):
    for i in range(num_books):
        was_used = (1 << i) & used_indices
        if was_used > 0 and not coprime(index + 1, i + 1):
            return False
    return True


@cache
def optimize_subset(used_indices, indices_left):
    recurred = False

    result = 0
    for i in range(num_books):
        bit = 1 << i
        used = bit & indices_left == 0

        if not used and coprime_with_all_used(i, used_indices):
            revenue = optimize_subset(used_indices | bit, indices_left ^ bit)
            recurred = True
            if revenue > result:
                result = revenue

    if not recurred:
        for i in range(num_books):
            bit = 1 << i
            if bit & used_indices > 0:
                result += book_revenues[i]

    return result


print(optimize_subset(0, 2**num_books - 1))
