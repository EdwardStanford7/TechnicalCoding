from math import pi

[num_segments, num_half_rings, radius] = list(map(float, input().split()))
[a_x, a_y, b_x, b_y] = list(map(float, input().split()))

a_radius = (a_y / num_half_rings) * radius
b_radius = (b_y / num_half_rings) * radius

segment_difference = abs(a_x - b_x)

inner_radius = min(a_radius, b_radius)
arc_length_along_inner = (segment_difference / num_segments) * inner_radius * pi

direct_distance = arc_length_along_inner + abs(a_radius - b_radius)
through_center_distance = a_radius + b_radius

print(min(direct_distance, through_center_distance))
