#include <string>
#include <fstream>
#include <iostream>
#include <vector>

int main()
{
    std::ifstream input("inputs/day9.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day9.txt\n";
        return 1;
    }
   
    std::vector<long long int> numbers;
    
    std::string line;
    while (std::getline (input,line))
    {
        numbers.push_back(std::stoll(line));
    }
    
    long long int result1 = 0;
    
    for(int i = 25; i < numbers.size(); ++i)
    {
        bool tf = false;
        for(int j = i-25; j < i; ++j)
        {
            for(int k = j+1; k < i; ++k)
            {
                if(numbers.at(j)+numbers.at(k) == numbers.at(i))
                {
                    tf = true;
                    break;
                }
            }
            if(tf)
                break;
        }
        if(!tf)
        {
            result1 = numbers.at(i);
            break;
        }
    }
    std::cout << result1 << std::endl;
    
    long long int result2;
    long long int lowest = 1000000000000000;
    long long int highest = 0;
    
    for(int i = 0; i < numbers.size(); ++i)
    {
        int sum = 0;
        for(int j = i; j < numbers.size(); ++j)
        {
            sum += numbers.at(j);
            if(sum == result1)
            {
                for(int k = i; k < j; ++k)
                {
                    if(numbers.at(k) < lowest)
                        lowest = numbers.at(k);
                    if(numbers.at(k) > highest)
                        highest = numbers.at(k);
                }
            }
        }
    }
    result2 = lowest+highest;
    std::cout << result2 << std::endl;
}
