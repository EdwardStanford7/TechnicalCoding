#include <string>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <sstream>

void bag_contains(std::vector<std::string> &bag_contents, std::unordered_map<std::string, std::vector<std::string>> &all_bags, int &result2);

int main()
{
    std::ifstream input("inputs/day7.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day7.txt\n";
        return 1;
    }
    
    std::unordered_map<std::string, std::vector<std::string>> all_bags;
       
    std::string line;
    while (std::getline (input,line))
    {
        std::stringstream linestream (line);
        std::string word;
        std::vector<std::string> separated_line;
        std::vector<std::string> bag_output;
        while (std::getline (linestream,word,' '))
        {
            separated_line.push_back(word);
        }
        for(int i = 4; i < separated_line.size(); ++i)
        {
            if(i % 4 == 0)
            {
                if(separated_line.at(i) != "no")
                    for(int j = 0; j < std::stoi(separated_line.at(i)); ++j)
                    {
                        bag_output.push_back(separated_line.at(i+1)+separated_line.at(i+2));
                    }
            }
        }
        all_bags.insert({separated_line.at(0)+separated_line.at(1), bag_output});
    }
    std::unordered_set<std::string> result1;
    std::unordered_set<std::string> searches1 {"shinygold"};
    
    while(searches1.size() != 0)
    {
        std::string bag = *searches1.begin();
        if(result1.find(bag) == result1.end())
        {
            for(auto elem: all_bags)
            {
                for(int i = 0; i < elem.second.size(); ++i)
                {
                    if(elem.second.at(i) == bag)
                    {
                        searches1.insert(elem.first);
                    }
                }
            }
            result1.insert(bag);
        }
        searches1.erase(bag);
    }
    std::cout << result1.size()-1 << std::endl;
    
    int result2 = 0;
    
    bag_contains(all_bags.at("shinygold"), all_bags, result2);
    
    std::cout << result2 << std::endl;
}

void bag_contains(std::vector<std::string> &bag_contents, std::unordered_map<std::string, std::vector<std::string>> &all_bags, int &result2)
{
    for(int i = 0; i < bag_contents.size(); ++i)
    {
        bag_contains(all_bags.at(bag_contents.at(i)), all_bags, result2);
        result2 += 1;
    }
}

