from heapq import *

[n, k] = list(map(int, input().split()))
prep_times = sorted(list(map(int, input().split())))

baristas = []
for i in range(k):
    heappush(baristas, 0)

running_sum = 0
for time in prep_times:
    lowest_time = heappop(baristas)
    lowest_time += time
    running_sum += lowest_time
    heappush(baristas, lowest_time)

print(running_sum)
