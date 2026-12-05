from heapq import heappush, heappop

[num_stations, num_trains] = list(map(int, input().split()))
stations = [[] for _ in range(num_stations + 1)]

for _ in range(num_trains):
    [src_station, dest_station, dep_time, arr_time] = list(map(int, input().split()))
    stations[src_station].append((dest_station, dep_time, arr_time))

for i in range(len(stations)):
    stations[i].sort(key=(lambda station: station[1]), reverse=True)

start_state = (0, 1, 0)
heap = []
visited = set()
heappush(heap, start_state)

while len(heap) > 0:
    [priority, current_station, time] = heappop(heap)
    if (current_station, time) in visited:
        continue
    visited.add((current_station, time))

    if current_station == num_stations:
        print(priority)
        exit(0)

    for [dest_station, dep_time, arr_time] in stations[current_station]:
        if time > dep_time:
            break
        heappush(heap, (priority + dep_time - time, dest_station, arr_time))

print(-1)
