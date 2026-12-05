num_mountains = int(input())
mountains = list(map(int, input().split()))

current_lowest_mountain = 10000000000
current_highest_mountain = 0
current_left_mountain = mountains[0]
max_jump_distance = 0

for i in range(1, num_mountains):
    current_mountain = mountains[i]

    print(f"\ncurrent: {current_mountain}")
    print(f"Left: {current_left_mountain}")
    print(f"lowest: {current_lowest_mountain}")
    print(f"highest: {current_highest_mountain}")
    print(f"max: {max_jump_distance}")

    if current_mountain < current_left_mountain:
        print(f"still inside bridge")
        if current_mountain < current_lowest_mountain:
            current_lowest_mountain = current_mountain
        if current_mountain > current_highest_mountain:
            current_highest_mountain = current_mountain
        continue
    else:
        jump_distance = current_left_mountain - current_lowest_mountain
        print(f"making new bridge, distance for old was {jump_distance}")
        if jump_distance > max_jump_distance:
            max_jump_distance = jump_distance
        current_left_mountain = current_mountain
        current_lowest_mountain = 10000000000
        current_highest_mountain = 0

print(f"\ncurrent: {current_mountain}")
print(f"Left: {current_left_mountain}")
print(f"lowest: {current_lowest_mountain}")
print(f"highest: {current_highest_mountain}")
print(f"max: {max_jump_distance}")


if current_left_mountain > current_highest_mountain:
    distance = current_highest_mountain - current_lowest_mountain
    print(f"making new bridge, distance for old was {distance}")
    if distance > max_jump_distance:
        max_jump_distance = distance

print(max_jump_distance)


# num_mountains = int(input())
# mountains = list(map(int, input().split()))

# max_jump_distance = 0

# current_lowest_mountain = 10000000000
# current_left_mountain = mountains[0]

# for i in range(1, num_mountains):
#     current_mountain = mountains[i]
#     if current_mountain < current_left_mountain:
#         if current_mountain < current_lowest_mountain:
#             current_lowest_mountain = current_mountain
#         continue
#     else:
#         jump_distance = current_left_mountain - current_lowest_mountain
#         if jump_distance > max_jump_distance:
#             max_jump_distance = jump_distance
#         current_left_mountain = current_mountain

# mountains = list(reversed(mountains))

# current_lowest_mountain = 10000000000
# current_left_mountain = mountains[0]

# for i in range(1, num_mountains):
#     current_mountain = mountains[i]
#     if current_mountain < current_left_mountain:
#         if current_mountain < current_lowest_mountain:
#             current_lowest_mountain = current_mountain
#         continue
#     else:
#         jump_distance = current_left_mountain - current_lowest_mountain
#         if jump_distance > max_jump_distance:
#             max_jump_distance = jump_distance
#         current_left_mountain = current_mountain

# print(max_jump_distance)
