#include "days.hpp"

#include <algorithm>
#include <charconv>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string_view>

struct Day {
    int number;
    DayResult (*run)(std::istream &);
    bool uses_file = true;
};

int main(int argc, char *argv[]) {
    const Day days[] = {
        {1, day1::run},          {2, day2::run},
        {3, day3::run},          {4, day4::run},
        {5, day5::run},          {6, day6::run},
        {7, day7::run},          {8, day8::run},
        {9, day9::run},          {10, day10::run},
        {11, day11::run},        {12, day12::run},
        {13, day13::run, false}, {14, day14::run},
        {15, day15::run, false}, {16, day16::run},
        {17, day17::run, false}, {18, day18::run},
        {19, day19::run},        {20, day20::run},
        {21, day21::run},        {22, day22::run},
        {23, day23::run, false}, {24, day24::run},
        {25, day25::run, false},
    };

    auto usage = [&] {
        std::cerr << "Usage: " << argv[0] << " [day (1-"
                  << std::rbegin(days)->number << ")]\n";
        return 2;
    };
    if (argc > 2)
        return usage();

    int selected_day = 0;
    if (argc == 2) {
        const std::string_view arg(argv[1]);
        const auto end = arg.data() + arg.size();
        const auto [ptr, error] =
            std::from_chars(arg.data(), end, selected_day);
        if (error != std::errc{} || ptr != end ||
            std::none_of(std::begin(days), std::end(days), [&](const Day &day) {
                return day.number == selected_day;
            }))
            return usage();
    }

    std::cout << "Advent of Code 2020\n";
    int status = 0;
    for (const auto &day : days) {
        if (selected_day != 0 && day.number != selected_day)
            continue;
        try {
            std::ifstream input;
            std::istringstream empty;
            if (day.uses_file) {
                const auto path =
                    "inputs/day" + std::to_string(day.number) + ".txt";
                input.open(path);
                if (!input || input.peek() == std::istream::traits_type::eof())
                    throw std::runtime_error(
                        "Missing, unreadable, or empty input: " + path);
            }
            const auto result = day.run(
                day.uses_file ? static_cast<std::istream &>(input) : empty);
            std::cout << "Day " << day.number << ":\n\tPart 1: " << result.part1
                      << "\n\tPart 2: "
                      << result.part2.value_or("Not applicable") << '\n';
        } catch (const std::exception &error) {
            std::cerr << "Day " << day.number << ": " << error.what() << '\n';
            status = 1;
        }
    }
    return status;
}
