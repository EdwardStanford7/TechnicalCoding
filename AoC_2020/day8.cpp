#include "days.hpp"

#include <istream>
#include <string>
#include <utility>
#include <vector>

namespace day8 {

std::pair<int, bool> run_code(std::vector<std::string> &code);

DayResult run(std::istream &input) {

    std::vector<std::string> code;

    std::string line;

    while (std::getline(input, line)) {
        code.push_back(line);
    }

    int result1 = run_code(code).first;

    int result2 = 0;

    for (int i = 0; i < code.size(); ++i) {
        if (code.at(i).substr(0, 3) != "acc") {
            if (code.at(i).substr(0, 3) == "nop") {
                code.at(i).replace(0, 3, "jmp");
                std::pair<int, bool> result = run_code(code);

                if (result.second) {
                    result2 = result.first;
                    break;
                }

                code.at(i).replace(0, 3, "nop");
            }

            else if (code.at(i).substr(0, 3) == "jmp") {
                code.at(i).replace(0, 3, "nop");
                std::pair<int, bool> result = run_code(code);

                if (result.second) {
                    result2 = result.first;
                    break;
                }

                code.at(i).replace(0, 3, "jmp");
            }
        }
    }
    return {std::to_string(result1), std::to_string(result2)};
}

std::pair<int, bool> run_code(std::vector<std::string> &code) {
    std::vector<bool> code_used_or_not;

    for (int i = 0; i < code.size(); ++i)
        code_used_or_not.push_back(false);

    int accumulator = 0;

    bool tf = false;

    for (int i = 0;; ++i) {
        if (i == code.size()) {
            tf = true;
            break;
        }

        if (code_used_or_not.at(i))
            break;

        code_used_or_not.at(i) = true;

        if (code.at(i).substr(0, 3) == "acc")
            accumulator += std::stoi(code.at(i).substr(4, 4));

        else if (code.at(i).substr(0, 3) == "jmp")
            i += (std::stoi(code.at(i).substr(4, 4)) - 1);
    }
    return std::make_pair(accumulator, tf);
}

} // namespace day8
