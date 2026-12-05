price = int(input())
num_people = int(input())
salaries = [int(input()) for _ in range(num_people)]
salaries.sort()

min_difference = 1000000000000000000
best_vals = (0, 0)

for i in range(num_people):
    sum = 0
    can_buy = False
    for j in range(i, num_people):
        sum += salaries[j]
        if sum >= price:
            can_buy = True
            difference = salaries[j] - salaries[i]
            if difference <= min_difference:
                min_difference = difference
                best_vals = (salaries[i], salaries[j])
            break
    if not can_buy:
        break

print(f"{best_vals[0]} {best_vals[1]}")
