#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <unordered_set>

int main()
{
    std::ifstream input("inputs/day10.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day10.txt\n";
        return 1;
    }
   
    std::vector<int> adapters_joltage {0};
    
    std::string line;
    while (std::getline (input,line))
    {
        adapters_joltage.push_back(std::stoi(line));
    }
    
    std::sort(adapters_joltage.begin(), adapters_joltage.end());
    
    adapters_joltage.push_back(adapters_joltage.at(adapters_joltage.size()-1)+3);
    
    int num_dif1 = 0;
    int num_dif3 = 0;
    int result1;
    
    for(int i = 1; i < adapters_joltage.size(); ++i)
    {
        if(adapters_joltage.at(i)-adapters_joltage.at(i-1) == 1)
            num_dif1 += 1;
        if(adapters_joltage.at(i)-adapters_joltage.at(i-1) == 3)
            num_dif3 += 1;
    }
    result1 = num_dif1*num_dif3;
    std::cout << result1 << std::endl;
    
    long long int result2 = 1;
        
    std::vector<long long int> num_ways_to_numbers {1,1,2};
    
    for(int i = 3; i < adapters_joltage.size(); ++i)
    {
        long long int num_ways = 0;
        if(adapters_joltage.at(i-3) >= adapters_joltage.at(i)-3)
            num_ways += num_ways_to_numbers.at(i-3);
        if(adapters_joltage.at(i-2) >= adapters_joltage.at(i)-3)
            num_ways += num_ways_to_numbers.at(i-2);
        if(adapters_joltage.at(i-1) >= adapters_joltage.at(i)-3)
            num_ways += num_ways_to_numbers.at(i-1);
        num_ways_to_numbers.push_back(num_ways);
    }
    
    result2 = num_ways_to_numbers.at(num_ways_to_numbers.size()-1);
    
    std::cout << result2 << std::endl;
}

