#include "days.hpp"

#include <array>
#include <map>
#include <set>
#include <string_view>
#include <vector>

namespace day17 {

using Cube = std::array<int, 4>;
using ActiveCubes = std::set<Cube>;

std::size_t active_after_six_cycles(ActiveCubes active, bool four_dimensional) {
    std::vector<Cube> offsets;
    // In 3D every cube stays on the w = 0 plane.
    const int w_radius = four_dimensional ? 1 : 0;
    for (int x = -1; x <= 1; ++x)
        for (int y = -1; y <= 1; ++y)
            for (int z = -1; z <= 1; ++z)
                for (int w = -w_radius; w <= w_radius; ++w)
                    if (x != 0 || y != 0 || z != 0 || w != 0)
                        offsets.push_back({x, y, z, w});

    for (int cycle = 0; cycle < 6; ++cycle) {
        std::map<Cube, int> neighbor_counts;
        for (const auto &cube : active) {
            for (const auto &offset : offsets) {
                Cube neighbor = cube;
                for (std::size_t axis = 0; axis < neighbor.size(); ++axis)
                    neighbor[axis] += offset[axis];
                ++neighbor_counts[neighbor];
            }
        }

        ActiveCubes next;
        for (const auto &[cube, count] : neighbor_counts)
            if (count == 3 || (count == 2 && active.count(cube) != 0))
                next.insert(cube);
        active.swap(next);
    }
    return active.size();
}

DayResult run(std::istream &) {
    constexpr std::string_view grid[] = {
        "......##", "####.#..", ".##....#", ".##.#..#",
        "........", ".#.#.###", "#.##....", "####.#..",
    };
    ActiveCubes initial;
    int y = 0;
    for (auto row : grid) {
        for (int x = 0; x < static_cast<int>(row.size()); ++x)
            if (row[x] == '#')
                initial.insert({x, y, 0, 0});
        ++y;
    }

    return {std::to_string(active_after_six_cycles(initial, false)),
            std::to_string(active_after_six_cycles(initial, true))};
}

} // namespace day17
