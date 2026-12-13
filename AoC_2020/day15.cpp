#include <string>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>

int main()
{
    std::ifstream input("inputs/day15.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day15.txt\n";
        return 1;
    }
    std::string line;
    std::getline(input, line);
    std::stringstream values(line);
    std::vector<int> starting_numbers;
    for(std::string value; std::getline(values, value, ',');)
        starting_numbers.push_back(std::stoi(value));
    if(starting_numbers.empty())
        return 1;

    int last_number = starting_numbers.back();
    std::unordered_map<int,int> numbers_last_used;
    for(int i = 0; i + 1 < starting_numbers.size(); ++i)
        numbers_last_used[starting_numbers[i]] = i;

    for(int i = starting_numbers.size() - 1; i < 29999999; ++i)
    {
        int new_number;
        
        if(numbers_last_used.find(last_number) == numbers_last_used.end())
            new_number = 0;
        else
            new_number = i - numbers_last_used.at(last_number);
        
        numbers_last_used[last_number] = i;
        last_number = new_number;
    }
    std::cout << last_number << std::endl;
}
