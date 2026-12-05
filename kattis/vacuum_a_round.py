from functools import cache
from math import atan2, cos, pi, sin, sqrt

[radius, num_outlets, num_outlets_to_use, power_cord_length] = list(
    map(int, input().split())
)

outlets = [float(input()) for _ in range(num_outlets)]


def area_between_vacuums(index1, index2):
    circles = [
        (0.0, 0.0, float(radius)),
        (
            radius * cos(outlets[index1]),
            radius * sin(outlets[index1]),
            float(power_cord_length),
        ),
        (
            radius * cos(outlets[index2]),
            radius * sin(outlets[index2]),
            float(power_cord_length),
        ),
    ]
    epsilon = 1e-10

    def inside_all(x, y):
        return all(
            (x - cx) ** 2 + (y - cy) ** 2 <= r * r + epsilon for cx, cy, r in circles
        )

    # Collect each point where two circle boundaries meet.  Such points are
    # the only possible endpoints of arcs on the intersection's boundary.
    angles = [[] for _ in circles]
    for i in range(len(circles)):
        x1, y1, r1 = circles[i]
        for j in range(i + 1, len(circles)):
            x2, y2, r2 = circles[j]
            dx, dy = x2 - x1, y2 - y1
            distance = sqrt(dx * dx + dy * dy)
            if (
                distance <= epsilon
                or distance >= r1 + r2 - epsilon
                or distance <= abs(r1 - r2) + epsilon
            ):
                continue

            along = (r1 * r1 - r2 * r2 + distance * distance) / (2 * distance)
            height = sqrt(max(0.0, r1 * r1 - along * along))
            base_x = x1 + along * dx / distance
            base_y = y1 + along * dy / distance
            offset_x = -height * dy / distance
            offset_y = height * dx / distance

            for px, py in (
                (base_x + offset_x, base_y + offset_y),
                (base_x - offset_x, base_y - offset_y),
            ):
                angles[i].append(atan2(py - y1, px - x1) % (2 * pi))
                angles[j].append(atan2(py - y2, px - x2) % (2 * pi))

    area = 0.0
    for (cx, cy, r), circle_angles in zip(circles, angles):
        # Remove duplicate angles caused by a point shared by all three disks.
        circle_angles = sorted(circle_angles)
        unique_angles = []
        for angle in circle_angles:
            if not unique_angles or angle - unique_angles[-1] > epsilon:
                unique_angles.append(angle)

        if not unique_angles:
            # With no crossings, this boundary is either entirely in the
            # intersection (one disk contains all the others) or irrelevant.
            if inside_all(cx + r, cy):
                area += pi * r * r
            continue

        for start, end in zip(
            unique_angles, unique_angles[1:] + [unique_angles[0] + 2 * pi]
        ):
            middle = (start + end) / 2
            if not inside_all(cx + r * cos(middle), cy + r * sin(middle)):
                continue

            # Integral of (x dy - y dx) / 2 over this counter-clockwise arc.
            x_start, y_start = cx + r * cos(start), cy + r * sin(start)
            x_end, y_end = cx + r * cos(end), cy + r * sin(end)
            sweep = end - start
            area += 0.5 * (
                x_start * y_end - y_start * x_end + r * r * (sweep - sin(sweep))
            )

    return max(area, 0.0)


def outlet_subset_area(outlets_used):
    """Return the floor area covered by at least one selected outlet."""
    selected = [i for i in range(num_outlets) if ((1 << i) & outlets_used) != 0]
    if not selected:
        return 0.0

    # Circle 0 is the room; every other circle is one vacuum's reach.
    circles = [(0.0, 0.0, float(radius))] + [
        (radius * cos(outlets[i]), radius * sin(outlets[i]), float(power_cord_length))
        for i in selected
    ]
    epsilon = 1e-10
    angles = [[] for _ in circles]

    # Split every circle at all intersections, leaving arcs that are either
    # wholly on the union boundary or wholly hidden inside another circle.
    for i, (x1, y1, r1) in enumerate(circles):
        for j in range(i + 1, len(circles)):
            x2, y2, r2 = circles[j]
            dx, dy = x2 - x1, y2 - y1
            distance = sqrt(dx * dx + dy * dy)
            if (
                distance <= epsilon
                or distance >= r1 + r2 - epsilon
                or distance <= abs(r1 - r2) + epsilon
            ):
                continue

            along = (r1 * r1 - r2 * r2 + distance * distance) / (2 * distance)
            height = sqrt(max(0.0, r1 * r1 - along * along))
            base_x = x1 + along * dx / distance
            base_y = y1 + along * dy / distance
            offset_x, offset_y = -height * dy / distance, height * dx / distance
            for px, py in (
                (base_x + offset_x, base_y + offset_y),
                (base_x - offset_x, base_y - offset_y),
            ):
                angles[i].append(atan2(py - y1, px - x1) % (2 * pi))
                angles[j].append(atan2(py - y2, px - x2) % (2 * pi))

    def in_circle(x, y, circle):
        cx, cy, r = circle
        return (x - cx) ** 2 + (y - cy) ** 2 <= r * r + epsilon

    area = 0.0
    for i, ((cx, cy, r), circle_angles) in enumerate(zip(circles, angles)):
        unique_angles = []
        for angle in sorted(circle_angles):
            if not unique_angles or angle - unique_angles[-1] > epsilon:
                unique_angles.append(angle)
        if not unique_angles:
            unique_angles = [0.0]

        for start, end in zip(
            unique_angles, unique_angles[1:] + [unique_angles[0] + 2 * pi]
        ):
            middle = (start + end) / 2
            x, y = cx + r * cos(middle), cy + r * sin(middle)

            if i == 0:
                # Retain room-boundary arcs reached by at least one vacuum.
                keep_arc = any(in_circle(x, y, vacuum) for vacuum in circles[1:])
            else:
                # Retain vacuum-boundary arcs inside the room and outside all
                # other selected vacuums.
                keep_arc = in_circle(x, y, circles[0]) and not any(
                    in_circle(x, y, other)
                    for j, other in enumerate(circles[1:], start=1)
                    if j != i
                )

            if keep_arc:
                x_start, y_start = cx + r * cos(start), cy + r * sin(start)
                x_end, y_end = cx + r * cos(end), cy + r * sin(end)
                sweep = end - start
                area += 0.5 * (
                    x_start * y_end - y_start * x_end + r * r * (sweep - sin(sweep))
                )

    return max(area, 0.0)


@cache
def pick_k_outlets(used_outlets, outlets_left, num_used_outlets):
    if num_used_outlets == num_outlets_to_use:
        return outlet_subset_area(used_outlets)

    max_area = 0
    for i in range(num_outlets):
        bit = 1 << i

        if (bit & outlets_left) != 0:
            area = pick_k_outlets(
                used_outlets | bit, outlets_left ^ bit, num_used_outlets + 1
            )

            if area > max_area:
                max_area = area

    return max_area


print(pick_k_outlets(0, 2**num_outlets - 1, 0))
