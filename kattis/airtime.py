def is_airtime(point_1, point_2, point_3):
    slope_1 = point_2 - point_1
    slope_2 = point_3 - point_2
    return slope_2 < slope_1


num_measurements = int(input())
measurements = [int(input()) for i in range(num_measurements)]

total_airtime = 0

for i in range(2, len(measurements)):
    if is_airtime(measurements[i - 2], measurements[i - 1], measurements[i]):
        total_airtime += 1

print(total_airtime)
