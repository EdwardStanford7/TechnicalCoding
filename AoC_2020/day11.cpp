#include "days.hpp"

#include <algorithm>
#include <istream>
#include <stdexcept>
#include <string>
#include <vector>

namespace day11 {

using Layout = std::vector<std::string>;

int occupied_neighbors(const Layout &layout, int row, int col, bool visible) {
    const int height = static_cast<int>(layout.size());
    const int width = static_cast<int>(layout.front().size());
    int occupied = 0;

    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0)
                continue;

            for (int r = row + dr, c = col + dc;
                 r >= 0 && r < height && c >= 0 && c < width;
                 r += dr, c += dc) {
                const char cell = layout[r][c];
                if (cell == '#')
                    ++occupied;
                if (!visible || cell != '.')
                    break;
            }
        }
    }
    return occupied;
}

std::size_t occupied_at_equilibrium(Layout layout, bool visible,
                                    int threshold) {
    const int height = static_cast<int>(layout.size());
    const int width = static_cast<int>(layout.front().size());
    Layout next = layout;

    while (true) {
        for (int row = 0; row < height; ++row) {
            for (int col = 0; col < width; ++col) {
                const char cell = layout[row][col];
                if (cell == '.')
                    continue;

                const int occupied =
                    occupied_neighbors(layout, row, col, visible);
                if (cell == 'L' && occupied == 0)
                    next[row][col] = '#';
                else if (cell == '#' && occupied >= threshold)
                    next[row][col] = 'L';
                else
                    next[row][col] = cell;
            }
        }
        if (next == layout)
            break;
        layout.swap(next);
    }

    std::size_t occupied = 0;
    for (const auto &row : layout)
        occupied += std::count(row.begin(), row.end(), '#');
    return occupied;
}

DayResult run(std::istream &input) {
    Layout layout;
    for (std::string row; std::getline(input, row);) {
        if (!row.empty() && row.back() == '\r')
            row.pop_back();
        if (row.empty())
            continue;
        if ((!layout.empty() && row.size() != layout.front().size()) ||
            row.find_first_not_of(".L#") != std::string::npos) {
            throw std::invalid_argument("Invalid seating layout");
        }
        layout.push_back(row);
    }
    if (layout.empty())
        throw std::invalid_argument("Seating layout has no rows");

    return {std::to_string(occupied_at_equilibrium(layout, false, 4)),
            std::to_string(occupied_at_equilibrium(layout, true, 5))};
}

} // namespace day11
