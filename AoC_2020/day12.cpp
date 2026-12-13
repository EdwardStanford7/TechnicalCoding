#include "days.hpp"

#include <cmath>
#include <istream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace day12 {

DayResult run(std::istream &input) {
    std::vector<std::string> navigation_instructions;

    std::string line;

    while (std::getline(input, line)) {
        navigation_instructions.push_back(line);
    }

    int N_S = 0;
    int E_W = 0;

    std::unordered_map<int, char> directions{
        {90, 'E'}, {180, 'S'}, {270, 'W'}, {0, 'N'}};
    char direction_ship_is_facing = 'E';
    int direction_in_degrees = 90;

    for (int i = 0; i < navigation_instructions.size(); ++i) {
        if (navigation_instructions.at(i).at(0) == 'E')
            E_W += std::stoi(navigation_instructions.at(i).substr(
                1, navigation_instructions.at(i).size() - 1));
        else if (navigation_instructions.at(i).at(0) == 'W')
            E_W -= std::stoi(navigation_instructions.at(i).substr(
                1, navigation_instructions.at(i).size() - 1));
        else if (navigation_instructions.at(i).at(0) == 'N')
            N_S += std::stoi(navigation_instructions.at(i).substr(
                1, navigation_instructions.at(i).size() - 1));
        else if (navigation_instructions.at(i).at(0) == 'S')
            N_S -= std::stoi(navigation_instructions.at(i).substr(
                1, navigation_instructions.at(i).size() - 1));
        else if (navigation_instructions.at(i).at(0) == 'F') {
            if (direction_ship_is_facing == 'E')
                E_W += std::stoi(navigation_instructions.at(i).substr(
                    1, navigation_instructions.at(i).size() - 1));
            else if (direction_ship_is_facing == 'W')
                E_W -= std::stoi(navigation_instructions.at(i).substr(
                    1, navigation_instructions.at(i).size() - 1));
            else if (direction_ship_is_facing == 'N')
                N_S += std::stoi(navigation_instructions.at(i).substr(
                    1, navigation_instructions.at(i).size() - 1));
            else if (direction_ship_is_facing == 'S')
                N_S -= std::stoi(navigation_instructions.at(i).substr(
                    1, navigation_instructions.at(i).size() - 1));
        } else if (navigation_instructions.at(i).at(0) == 'L') {
            direction_in_degrees -=
                std::stoi(navigation_instructions.at(i).substr(
                    1, navigation_instructions.at(i).size() - 1));

            if (direction_in_degrees < 0)
                direction_in_degrees += 360;
            else if (direction_in_degrees >= 360)
                direction_in_degrees -= 360;

            direction_ship_is_facing = directions.at(direction_in_degrees);
        } else if (navigation_instructions.at(i).at(0) == 'R') {
            direction_in_degrees +=
                std::stoi(navigation_instructions.at(i).substr(
                    1, navigation_instructions.at(i).size() - 1));

            if (direction_in_degrees < 0)
                direction_in_degrees += 360;
            else if (direction_in_degrees >= 360)
                direction_in_degrees -= 360;

            direction_ship_is_facing = directions.at(direction_in_degrees);
        }
    }

    const int result1 = std::abs(N_S) + std::abs(E_W);

    std::pair<int, int> position_of_ship;
    std::pair<int, int> position_of_waypoint(10, 1);

    for (int i = 0; i < navigation_instructions.size(); ++i) {
        if (navigation_instructions.at(i).at(0) == 'E')
            position_of_waypoint.first +=
                std::stoi(navigation_instructions.at(i).substr(
                    1, navigation_instructions.at(i).size() - 1));
        else if (navigation_instructions.at(i).at(0) == 'W')
            position_of_waypoint.first -=
                std::stoi(navigation_instructions.at(i).substr(
                    1, navigation_instructions.at(i).size() - 1));
        else if (navigation_instructions.at(i).at(0) == 'N')
            position_of_waypoint.second +=
                std::stoi(navigation_instructions.at(i).substr(
                    1, navigation_instructions.at(i).size() - 1));
        else if (navigation_instructions.at(i).at(0) == 'S')
            position_of_waypoint.second -=
                std::stoi(navigation_instructions.at(i).substr(
                    1, navigation_instructions.at(i).size() - 1));
        else if (navigation_instructions.at(i).at(0) == 'L') {
            for (int j = 0;
                 j < std::stoi(navigation_instructions.at(i).substr(
                         1, navigation_instructions.at(i).size() - 1));
                 j += 90) {
                std::pair<int, int> new_waypoint(-position_of_waypoint.second,
                                                 position_of_waypoint.first);
                position_of_waypoint = new_waypoint;
            }
        } else if (navigation_instructions.at(i).at(0) == 'R') {
            for (int j = 0;
                 j < std::stoi(navigation_instructions.at(i).substr(
                         1, navigation_instructions.at(i).size() - 1));
                 j += 90) {
                std::pair<int, int> new_waypoint(position_of_waypoint.second,
                                                 -position_of_waypoint.first);
                position_of_waypoint = new_waypoint;
            }
        } else if (navigation_instructions.at(i).at(0) == 'F') {
            position_of_ship.first +=
                position_of_waypoint.first *
                std::stoi(navigation_instructions.at(i).substr(
                    1, navigation_instructions.at(i).size() - 1));
            position_of_ship.second +=
                position_of_waypoint.second *
                std::stoi(navigation_instructions.at(i).substr(
                    1, navigation_instructions.at(i).size() - 1));
        }
    }
    const int result2 =
        std::abs(position_of_ship.first) + std::abs(position_of_ship.second);
    return {std::to_string(result1), std::to_string(result2)};
}

} // namespace day12
