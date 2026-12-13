#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class Satellite_messages {
  public:
    explicit Satellite_messages(const std::vector<std::string> &input) {
        for (const auto &line : input) {
            const auto colon = line.find(':');
            auto &rule = rules[std::stoi(line.substr(0, colon))];
            std::istringstream body(line.substr(colon + 1));
            std::string token;
            if (body >> token && token.front() == '"') {
                rule.literal = token[1];
            } else {
                rule.alternatives.emplace_back();
                do {
                    if (token == "|")
                        rule.alternatives.emplace_back();
                    else
                        rule.alternatives.back().push_back(std::stoi(token));
                } while (body >> token);
            }
        }
    }

    void update_part_two_rules() {
        if (rules.count(8) && rules.count(11)) {
            rules.at(8) = Rule{'\0', {{42}, {42, 8}}};
            rules.at(11) = Rule{'\0', {{42, 31}, {42, 11, 31}}};
        }
    }

    int check_messages(const std::vector<std::string> &messages) const {
        int count = 0;
        for (const auto &message : messages) {
            Memo memo;
            const auto &ends = match(0, 0, message, memo);
            if (std::binary_search(ends.begin(), ends.end(), message.size()))
                ++count;
        }
        return count;
    }

  private:
    struct Rule {
        char literal;
        std::vector<std::vector<int>> alternatives;
    };

    using Position = std::string::size_type;
    using Positions = std::vector<Position>;
    using Memo =
        std::unordered_map<int, std::unordered_map<Position, Positions>>;

    std::unordered_map<int, Rule> rules;

    static void deduplicate(Positions &positions) {
        std::sort(positions.begin(), positions.end());
        positions.erase(std::unique(positions.begin(), positions.end()),
                        positions.end());
    }

    const Positions &match(int id, Position start, const std::string &message,
                           Memo &memo) const {
        auto &by_start = memo[id];
        const auto cached = by_start.find(start);
        if (cached != by_start.end())
            return cached->second;

        Positions ends;
        // The grammar has no empty matches. The recursive branches of rules 8
        // and 11 consume rule 42 first, so each recursive call starts later.
        if (start < message.size()) {
            const auto &rule = rules.at(id);
            if (rule.literal != '\0') {
                if (message[start] == rule.literal)
                    ends.push_back(start + 1);
            } else {
                for (const auto &sequence : rule.alternatives) {
                    Positions positions{start};
                    for (int child : sequence) {
                        Positions next;
                        for (Position position : positions) {
                            const auto &child_ends =
                                match(child, position, message, memo);
                            next.insert(next.end(), child_ends.begin(),
                                        child_ends.end());
                        }
                        deduplicate(next);
                        positions.swap(next);
                        if (positions.empty())
                            break;
                    }
                    ends.insert(ends.end(), positions.begin(), positions.end());
                }
                deduplicate(ends);
            }
        }
        return by_start.emplace(start, std::move(ends)).first->second;
    }
};

int main() {
    std::ifstream input("inputs/day19.txt");
    if (!input || input.peek() == std::char_traits<char>::eof()) {
        std::cerr << "Missing, unreadable, or empty input: inputs/day19.txt\n";
        return 1;
    }

    std::vector<std::string> rules;
    std::vector<std::string> messages;
    std::string line;
    bool reading_rules = true;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            reading_rules = false;
        else if (reading_rules)
            rules.push_back(line);
        else
            messages.push_back(line);
    }

    Satellite_messages matcher(rules);
    std::cout << "Part 1: " << matcher.check_messages(messages) << '\n';
    matcher.update_part_two_rules();
    std::cout << "Part 2: " << matcher.check_messages(messages) << '\n';
}
