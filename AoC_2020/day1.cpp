#include "days.hpp"

#include <istream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace day1 {

DayResult run(std::istream &input) {
    std::vector<int> expense_report;
    for (int expense; input >> expense;)
        expense_report.push_back(expense);

    std::optional<int> result1;
    std::optional<int> result2;
    for (int i = 0; i < expense_report.size(); ++i) {
        for (int j = i + 1; j < expense_report.size(); ++j) {
            if (expense_report.at(i) + expense_report.at(j) == 2020)
                result1 = expense_report.at(i) * expense_report.at(j);
        }
    }
    for (int i = 0; i < expense_report.size(); ++i) {
        for (int j = i + 1; j < expense_report.size(); ++j) {
            for (int k = j + 1; k < expense_report.size(); ++k) {
                if (expense_report.at(i) + expense_report.at(j) +
                        expense_report.at(k) ==
                    2020)
                    result2 = expense_report.at(i) * expense_report.at(j) *
                              expense_report.at(k);
            }
        }
    }
    if (!result1)
        throw std::runtime_error("No pair sums to 2020");
    if (!result2)
        throw std::runtime_error("No triple sums to 2020");
    return {std::to_string(*result1), std::to_string(*result2)};
}

} // namespace day1
