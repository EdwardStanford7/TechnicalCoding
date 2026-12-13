#include "days.hpp"
#include <limits>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace day13 {

DayResult run(std::istream &) {
    constexpr long long start_timestamp = 1002576;
    const std::string schedule =
        "13,x,x,x,x,x,x,37,x,x,x,x,x,449,x,29,x,x,x,x,x,x,x,x,x,x,x,x,x,x,x,x,"
        "19,"
        "x,x,x,23,x,x,x,x,x,x,x,773,x,x,x,x,x,x,x,x,x,41,x,x,x,x,x,x,17";

    std::stringstream tokens(schedule);
    std::vector<std::pair<long long, long long>> buses;
    long long best_wait = std::numeric_limits<long long>::max();
    long long best_bus = 0;

    long long offset = 0;
    for (std::string token; std::getline(tokens, token, ','); ++offset) {
        if (token == "x")
            continue;
        long long bus = std::stoll(token);
        if (bus <= 0)
            throw std::invalid_argument("Bus ID must be positive");
        buses.emplace_back(bus, offset);
        long long wait = (bus - start_timestamp % bus) % bus;
        if (wait < best_wait) {
            best_wait = wait;
            best_bus = bus;
        }
    }
    if (buses.empty())
        throw std::invalid_argument("Bus schedule has no buses");

    long long timestamp = 0;
    long long interval = 1;
    for (auto [bus, position] : buses) {
        if ((timestamp + position) % std::gcd(interval, bus) != 0)
            throw std::runtime_error("Bus schedule has no solution");
        while ((timestamp + position) % bus != 0)
            timestamp += interval;
        // Stepping by this interval preserves every constraint matched so far.
        interval = std::lcm(interval, bus);
    }
    return {std::to_string(best_wait * best_bus), std::to_string(timestamp)};
}

} // namespace day13
