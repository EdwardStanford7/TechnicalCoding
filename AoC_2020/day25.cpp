#include "days.hpp"

namespace day25 {

DayResult run(std::istream &) {
    constexpr long long card_public_key = 9093927;
    constexpr long long door_public_key = 11001876;
    constexpr long long modulus = 20201227;

    long long card_value = 1;
    long long encryption_key = 1;
    while (card_value != card_public_key) {
        card_value = card_value * 7 % modulus;
        encryption_key = encryption_key * door_public_key % modulus;
    }

    return {std::to_string(encryption_key), std::nullopt};
}

} // namespace day25
