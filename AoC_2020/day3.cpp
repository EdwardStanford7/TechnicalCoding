#include "days.hpp"

#include <istream>
#include <string>
#include <vector>

namespace day3 {

long long int sledding(int delta_x, int delta_y,
                       std::vector<std::string> &grid);

DayResult run(std::istream &input) {

    std::vector<std::string> grid;

    std::string line;
    int count = 0;
    while (std::getline(input, line)) {
        grid.push_back(line);
        for (int i = 0; i < 72; ++i)
            grid.at(count) += line;
        count += 1;
    }

    long long int result1 = sledding(3, 1, grid);
    long long int result2 = sledding(1, 1, grid) * result1 *
                            sledding(5, 1, grid) * sledding(7, 1, grid) *
                            sledding(1, 2, grid);
    return {std::to_string(result1), std::to_string(result2)};
}

long long int sledding(int delta_x, int delta_y,
                       std::vector<std::string> &grid) {
    int x = 0;
    int result = 0;
    for (int i = 0; i < grid.size(); i += delta_y) {
        if (grid.at(i).at(x) == '#')
            result += 1;
        x += delta_x;
    }
    return result;
}

} // namespace day3
