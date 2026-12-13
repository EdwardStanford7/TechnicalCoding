#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <bitset>

void all_possible_bit_value_arrangements(long long int value, std::string possible_bit_value_arrangement, int position_in_string, std::unordered_map< long long int, long long int> &memory_addresses);

int main()
{
    std::ifstream input("inputs/day14.txt");
    if (!input || input.peek() == std::char_traits<char>::eof()) {
        std::cerr << "Missing, unreadable, or empty input: inputs/day14.txt\n";
        return 1;
    }
    
    std::vector<std::string> initialization_program;
    std::unordered_map<long long int,long long int> memory_addresses;
    
    std::string line;
    
    while(std::getline (input, line))
    {
        initialization_program.push_back(line);
        if(line.at(1) == 'e')
        {
            std::string memory_address;
            
            for(int i = 4; ; ++i)
            {
                if(line.at(i) == ']')
                    break;
                memory_address += (line.at(i));
            }
            memory_addresses.insert({std::stoi(memory_address),0});
        }
    }

    std::string current_mask;
    for(int i = 0; i < initialization_program.size(); ++i)
    {
        if(initialization_program.at(i).at(1) == 'a')
            current_mask = initialization_program.at(i).substr(7,initialization_program.at(0).size());
        else
        {
            std::string memory_address;
            std::string value_to_be_set;
            int k;
            for(int j = 4; ; ++j)
            {
                if(initialization_program.at(i).at(j) == ']')
                {
                    k = j+4;
                    break;
                }
                memory_address += (initialization_program.at(i).at(j));
            }
            for(; k < initialization_program.at(i).size(); ++k)
                value_to_be_set += initialization_program.at(i).at(k);
            
            value_to_be_set = std::bitset<36>(std::stol(value_to_be_set)).to_string();
            
            for(int j = 0; j < current_mask.size(); ++j)
                if(current_mask.at(j) != 'X')
                    value_to_be_set.at(j) = current_mask.at(j);
                        
            long long int changed_value_to_be_set = std::stol(value_to_be_set, nullptr, 2);
            
            memory_addresses.at(std::stoi(memory_address)) = changed_value_to_be_set;
        }
    }
    
    long long int result = 0;
    
    for(auto address: memory_addresses)
        result += address.second;
    
    std::cout << "Part 1: " << result << std::endl;
    
    
//Part 2
    memory_addresses = {};
    result = 0;
    
    for(int i = 0; i < initialization_program.size(); ++i)
    {
        if(initialization_program.at(i).at(1) == 'a')
            current_mask = initialization_program.at(i).substr(7,initialization_program.at(0).size());
        else
        {
            std::string memory_address;
            std::string value_to_be_set;
            int k;
            for(int j = 4; ; ++j)
            {
                if(initialization_program.at(i).at(j) == ']')
                {
                    k = j+4;
                    break;
                }
                memory_address += (initialization_program.at(i).at(j));
            }
            for(; k < initialization_program.at(i).size(); ++k)
                value_to_be_set += initialization_program.at(i).at(k);
                        
            memory_address = std::bitset<36>(std::stol(memory_address)).to_string();
            
            for(int j = 0; j < current_mask.size(); ++j)
                if(current_mask.at(j) != '0')
                    memory_address.at(j) = current_mask.at(j);
            
            std::string possible_bit_value_arrangement = memory_address;
            long long int value = std::stol(value_to_be_set);
            
            all_possible_bit_value_arrangements(value, possible_bit_value_arrangement, 0, memory_addresses);
        }
    }
    for(auto address: memory_addresses)
        result += address.second;
    
    std::cout << "Part 2: " << result << std::endl;
}

void all_possible_bit_value_arrangements(long long int value, std::string possible_bit_value_arrangement, int position_in_string, std::unordered_map< long long int, long long int> &memory_addresses)
{
    for(int i = position_in_string; i < possible_bit_value_arrangement.size(); ++i)
    {
        if(possible_bit_value_arrangement.at(i) == 'X')
        {
            possible_bit_value_arrangement.at(i) = '0';
            all_possible_bit_value_arrangements(value, possible_bit_value_arrangement, i+1, memory_addresses);
            possible_bit_value_arrangement.at(i) = '1';
        }
    }
    memory_addresses[std::stol(possible_bit_value_arrangement, nullptr, 2)] = value;
}

