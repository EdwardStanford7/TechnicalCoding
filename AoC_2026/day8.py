seed = "hrcqnwdf"
password_start = 1454
password_length = 16

password = seed
n = 1
while len(password) < password_start + password_length:
    password += password[n - 1 : 2 * n - 1][::-1]
    n += 1
part1 = password[password_start - 1 : password_start + password_length - 1]

# password_start += 100000000000000
# password = seed
# n = 1
# while len(password) < password_start + password_length:
#     password += password[n - 1 : 2 * n - 1][::-1]
#     n += 1
# part2 = password[password_start - 1 : password_start + password_length - 1]

print(f"Part 1: {part1}")
# print(f"Part 2: {part2}")
