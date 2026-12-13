#include <array>
#include <iostream>
#include <vector>

constexpr std::array<int, 7> starting_numbers{9, 12, 1, 4, 17, 0, 18};

int spoken_at(int target_turn) {
    std::vector<int> last_seen(target_turn, 0);
    int turn = 1;
    for (; turn < static_cast<int>(starting_numbers.size()); ++turn)
        last_seen[starting_numbers[turn - 1]] = turn;

    int spoken = starting_numbers.back();
    for (; turn < target_turn; ++turn) {
        int previous_turn = last_seen[spoken];
        last_seen[spoken] = turn;
        spoken = previous_turn == 0 ? 0 : turn - previous_turn;
    }
    return spoken;
}

int main() {
    std::cout << "Part 1: " << spoken_at(2020) << '\n';
    std::cout << "Part 2: " << spoken_at(30'000'000) << '\n';
}
