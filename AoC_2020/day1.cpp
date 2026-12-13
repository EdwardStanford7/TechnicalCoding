#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ifstream input("inputs/day1.txt");
    if (!input || input.peek() == std::char_traits<char>::eof()) {
        std::cerr << "Missing, unreadable, or empty input: inputs/day1.txt\n";
        return 1;
    }
    std::vector<int> expense_report;
    for (int expense; input >> expense;)
        expense_report.push_back(expense);

    for (int i = 0; i < expense_report.size(); ++i) {
        for (int j = i + 1; j < expense_report.size(); ++j) {
            if (expense_report.at(i) + expense_report.at(j) == 2020)
                std::cout << "Part 1: "
                          << expense_report.at(i) * expense_report.at(j)
                          << std::endl;
        }
    }
    for (int i = 0; i < expense_report.size(); ++i) {
        for (int j = i + 1; j < expense_report.size(); ++j) {
            for (int k = j + 1; k < expense_report.size(); ++k) {
                if (expense_report.at(i) + expense_report.at(j) +
                        expense_report.at(k) ==
                    2020)
                    std::cout << "Part 2: "
                              << expense_report.at(i) * expense_report.at(j) *
                                     expense_report.at(k)
                              << std::endl;
            }
        }
    }
}
