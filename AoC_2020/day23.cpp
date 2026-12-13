#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>


class Cups {
public:
    Cups(std::vector<unsigned long> labels)
    {
        for(unsigned long i = 0; i < labels.size()-1; ++i)
        {
            map_clockwise.insert(std::make_pair(labels.at(i), labels.at(i+1)));
        }
        map_clockwise.insert(std::make_pair(labels.at(labels.size()-1), labels.at(0)));
        for(unsigned long i = labels.size()-1; i > 0; --i)
        {
            map_counterclockwise.insert(std::make_pair(labels.at(i),labels.at(i-1)));
        }
        map_counterclockwise.insert(std::make_pair(labels.at(0),labels.at(labels.size()-1)));
        
        current_label = labels.at(0);
        num_labels = labels.size();
    }
    
    std::vector<unsigned long> play_game(unsigned long num_moves)
    {
        for(unsigned long i = 0; i < num_moves; ++i)
        {
            std::vector<unsigned long> picked_cups_lables = pick_labels();
            unsigned long destination_label = get_destination_label();
            place_cups(picked_cups_lables, destination_label);
            current_label = map_clockwise.at(current_label);
        }
        
        return get_result();
    }
private:
    std::unordered_map<unsigned long,unsigned long> map_clockwise;
    std::unordered_map<unsigned long,unsigned long> map_counterclockwise;
    unsigned long current_label;
    unsigned long num_labels;
    
    void remove_label(unsigned long cup_label)
    {
        unsigned long clockwise_label = map_clockwise.at(cup_label);
        unsigned long counterclockwise_label = map_counterclockwise.at(cup_label);
        map_clockwise.erase(cup_label);
        map_counterclockwise.erase(cup_label);
        map_clockwise.at(counterclockwise_label) = clockwise_label;
        map_counterclockwise.at(clockwise_label) = counterclockwise_label;
    }
    
    void place_label(unsigned long destination_label, unsigned long cup_label)
    {
        map_clockwise.insert(std::make_pair(cup_label, map_clockwise.at(destination_label)));
        map_clockwise.at(destination_label) = cup_label;
        map_counterclockwise.insert(std::make_pair(cup_label, destination_label));
        map_counterclockwise.at(map_clockwise.at(cup_label)) = cup_label;
    }
    
    std::vector<unsigned long> pick_labels()
    {
        std::vector<unsigned long> picked_cups_labels;
        for(int i = 0; i < 3; ++i)
        {
            unsigned long label_to_remove = map_clockwise.at(current_label);
            picked_cups_labels.push_back(label_to_remove);
            remove_label(label_to_remove);
        }
        return picked_cups_labels;
    }
    
    unsigned long get_destination_label()
    {
        for(unsigned long i = current_label-1;; --i)
        {
            if(i == 0)
                i += num_labels;
            if(map_counterclockwise.find(i) != map_counterclockwise.end())
                return i;
        }
    }

    void place_cups(std::vector<unsigned long> picked_cups_labels, unsigned long destination_label)
    {
        for(unsigned long i = 0; i < picked_cups_labels.size(); ++i)
        {
            place_label(destination_label, picked_cups_labels.at(i));
            destination_label = picked_cups_labels.at(i);
        }
    }

    std::vector<unsigned long> get_result()
    {
        std::vector<unsigned long> result;
        
        current_label = 1;
        
        for(unsigned long i = 0; i < num_labels-1; ++i)
        {
            current_label = map_clockwise.at(current_label);
            result.push_back(current_label);
        }
        
        return result;
    }
};


int main()
{
    std::ifstream puzzle_input("inputs/day23.txt");
    if(!puzzle_input || puzzle_input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day23.txt\n";
        return 1;
    }
    std::string labels;
    puzzle_input >> labels;
    if(labels.size() != 9 || labels.find_first_not_of("123456789") != std::string::npos ||
       std::unordered_set<char>(labels.begin(), labels.end()).size() != labels.size())
        return 1;

    std::vector<unsigned long> input;
    for(char label: labels)
        input.push_back(label - '0');

    Cups game1 = Cups(input);
    std::vector<unsigned long> result = game1.play_game(100);
    for(unsigned long i = 0; i < result.size(); ++i)
        std::cout << result.at(i);
    std::cout << std::endl;
    
//this part takes a couple minutes because unordered maps are trash
    
    for(unsigned long i = 10; i <= 1000000; ++i)
        input.push_back(i);
    
    Cups game2 = Cups(input);
    result = game2.play_game(10000000);
    std::cout << result.at(0)*result.at(1) << std::endl;
}
