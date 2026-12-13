#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

struct Field {
    std::string name;
    int first_min, first_max, second_min, second_max;

    bool accepts(int value) const {
        return (first_min <= value && value <= first_max) ||
               (second_min <= value && value <= second_max);
    }
};

std::vector<int> parse_ticket(const std::string &line) {
    std::vector<int> ticket;
    std::stringstream values(line);
    for (std::string value; std::getline(values, value, ',');)
        ticket.push_back(std::stoi(value));
    return ticket;
}

int main() {
    std::ifstream input("inputs/day16.txt");
    if (!input || input.peek() == std::char_traits<char>::eof()) {
        std::cerr << "Missing, unreadable, or empty input: inputs/day16.txt\n";
        return 1;
    }
    std::vector<Field> fields;
    std::vector<int> your_ticket;
    std::vector<std::vector<int>> nearby_tickets;
    enum class Section { fields, your_ticket, nearby_tickets };
    Section section = Section::fields;
    for (std::string line; std::getline(input, line);) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;
        if (line == "your ticket:")
            section = Section::your_ticket;
        else if (line == "nearby tickets:")
            section = Section::nearby_tickets;
        else if (section == Section::fields) {
            auto colon = line.find(':');
            Field field;
            if (colon == std::string::npos ||
                std::sscanf(line.c_str() + colon + 1, " %d-%d or %d-%d",
                            &field.first_min, &field.first_max,
                            &field.second_min, &field.second_max) != 4) {
                std::cerr << "Invalid field rule: " << line << '\n';
                return 1;
            }
            field.name = line.substr(0, colon);
            fields.push_back(field);
        } else if (section == Section::your_ticket)
            your_ticket = parse_ticket(line);
        else
            nearby_tickets.push_back(parse_ticket(line));
    }
    if (fields.empty() || your_ticket.size() != fields.size()) {
        std::cerr << "Your ticket does not match the field rules\n";
        return 1;
    }

    int error_rate = 0;
    std::vector<std::vector<int>> valid_tickets{your_ticket};
    for (const auto &ticket : nearby_tickets) {
        if (ticket.size() != fields.size()) {
            std::cerr << "Nearby ticket does not match the field count\n";
            return 1;
        }
        bool valid_ticket = true;
        for (int value : ticket) {
            bool valid_value = false;
            for (const auto &field : fields)
                if (field.accepts(value)) {
                    valid_value = true;
                    break;
                }
            if (!valid_value) {
                error_rate += value;
                valid_ticket = false;
            }
        }
        if (valid_ticket)
            valid_tickets.push_back(ticket);
    }
    std::cout << "Part 1: " << error_rate << '\n';

    std::vector<std::unordered_set<int>> possible_positions(fields.size());
    for (int i = 0; i < fields.size(); ++i)
        for (int pos = 0; pos < fields.size(); ++pos) {
            bool valid_position = true;
            for (const auto &ticket : valid_tickets)
                if (!fields[i].accepts(ticket[pos])) {
                    valid_position = false;
                    break;
                }
            if (valid_position)
                possible_positions[i].insert(pos);
        }

    long long product = 1;
    std::vector<bool> assigned(fields.size(), false);
    for (int remaining = fields.size(); remaining > 0; --remaining) {
        int field = 0;
        while (field < fields.size() &&
               (assigned[field] || possible_positions[field].size() != 1))
            ++field;
        if (field == fields.size()) {
            std::cerr << "Could not determine the remaining ticket fields\n";
            return 1;
        }

        int position = *possible_positions[field].begin();
        assigned[field] = true;
        for (auto &positions : possible_positions)
            positions.erase(position);
        if (fields[field].name.rfind("departure ", 0) == 0)
            product *= your_ticket[position];
    }
    std::cout << "Part 2: " << product << '\n';
}
