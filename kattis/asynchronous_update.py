import math

location_update_time = int(input())
display_update_time = 10
M = math.lcm(location_update_time, display_update_time)
max_lag_time = 0
for time in range(M):
    time_since_display = time % display_update_time
    time_since_location = time % location_update_time
    lag_time = time_since_location - time_since_display
    if lag_time > max_lag_time:
        max_lag_time = lag_time

print(max_lag_time)
