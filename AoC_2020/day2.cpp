#include "days.hpp"

#include <istream>
#include <string>
#include <vector>

namespace day2 {

bool is_part_one_valid(std::vector<int> password);
bool is_part_two_valid(std::vector<int> password);

DayResult run(std::istream &input) {
    std::vector<std::vector<int>> passwords;
    int first, second;
    char dash, letter, colon;
    std::string password;
    while (input >> first >> dash >> second >> letter >> colon >> password) {
        std::vector<int> entry{first, second, letter};
        entry.insert(entry.end(), password.begin(), password.end());
        passwords.push_back(entry);
    }
    int result1 = 0;
    for (int i = 0; i < passwords.size(); ++i) {
        if (is_part_one_valid(passwords.at(i)))
            result1 += 1;
    }

    int result2 = 0;
    for (int i = 0; i < passwords.size(); ++i) {
        if (is_part_two_valid(passwords.at(i)))
            result2 += 1;
    }
    return {std::to_string(result1), std::to_string(result2)};
}

bool is_part_one_valid(std::vector<int> password) {
    int result = 0;
    for (int i = 3; i < password.size(); ++i) {
        if (password.at(i) == password.at(2))
            result += 1;
    }
    if (result >= password.at(0) and result <= password.at(1))
        return true;
    else
        return false;
}
bool is_part_two_valid(std::vector<int> password) {
    if (password.at(password.at(0) + 2) == password.at(2))
        if (password.at(password.at(1) + 2) != password.at(2))
            return true;
    if (password.at(password.at(1) + 2) == password.at(2))
        if (password.at(password.at(0) + 2) != password.at(2))
            return true;
    return false;
}

} // namespace day2
