#include <string>
#include <iostream>
#include <fstream>
#include <limits>
#include <numeric>
#include <sstream>
#include <vector>

int main() {
  std::ifstream input("inputs/day13.txt");
  if (!input || input.peek() == std::char_traits<char>::eof()) {
    std::cerr << "Missing, unreadable, or empty input: inputs/day13.txt\n";
    return 1;
  }
  long long start_timestamp;
  std::string schedule;
  if (!(input >> start_timestamp >> schedule))
    return 1;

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
      return 1;
    buses.emplace_back(bus, offset);
    long long wait = (bus - start_timestamp % bus) % bus;
    if (wait < best_wait) {
      best_wait = wait;
      best_bus = bus;
    }
  }
  if (buses.empty())
    return 1;
  std::cout << "Part 1: " << best_wait * best_bus << '\n';

  long long timestamp = 0;
  long long interval = 1;
  for (auto [bus, position] : buses) {
    if ((timestamp + position) % std::gcd(interval, bus) != 0) {
      std::cerr << "Bus schedule has no solution\n";
      return 1;
    }
    while ((timestamp + position) % bus != 0)
      timestamp += interval;
    // Stepping by this interval preserves every constraint matched so far.
    interval = std::lcm(interval, bus);
  }
  std::cout << "Part 2: " << timestamp << '\n';
}
