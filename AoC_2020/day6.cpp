#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <sstream>
#include <unordered_set>

int get_num_questions_answered(std::vector<std::string> one_group_answers);
int get_num_questions_everybody_answered(std::vector<std::string> one_group_answers);

int main()
{
    std::ifstream input("inputs/day6.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day6.txt\n";
        return 1;
    }
   
    std::vector<std::vector<std::string>> answers;
    
    std::string line;
    int n = 0;
    answers.push_back({});
    while(std::getline (input,line))
    {
        if(line == "")
        {
            answers.push_back({});
            n += 1;
        }
        std::stringstream ss (line);
        std::string word;
        while(std::getline(ss, word,' '))
        {
            answers.at(n).push_back(word);
        }
    }
    
    int result1 = 0;
    int result2 = 0;
    
    for(int i = 0; i < answers.size(); ++i)
    {
        result1 += get_num_questions_answered(answers.at(i));
        result2 += get_num_questions_everybody_answered(answers.at(i));
    }
    
    std::cout << result1 << std::endl;
    std::cout << result2 << std::endl;
}

int get_num_questions_answered(std::vector<std::string> one_group_answers)
{
    std::unordered_set<char> letters {'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z'};
    int result = 0;
    
    for(int i = 0; i < one_group_answers.size(); ++i)
    {
        for(int j = 0; j < one_group_answers.at(i).size(); ++j)
        {
            if(letters.find(one_group_answers.at(i).at(j)) != letters.end())
                letters.erase(one_group_answers.at(i).at(j));
        }
    }
    result = 26 - letters.size();
    return result;
}

int get_num_questions_everybody_answered(std::vector<std::string> one_group_answers)
{
    int result = 0;
    
    std::vector<std::unordered_set<char>> answers;
    
    for(int i = 0; i < one_group_answers.size(); ++i)
    {
        std::unordered_set<char> one_persons_answers;
        for(int j = 0; j < one_group_answers.at(i).size(); ++j)
        {
            one_persons_answers.insert(one_group_answers.at(i).at(j));
        }
        answers.push_back(one_persons_answers);
    }
        
    for(auto elem: answers.at(0))
    {
        bool tf = true;

        for(int i = 1; i < answers.size(); ++i)
        {
            if(answers.at(i).find(elem) == answers.at(i).end())
            {
                tf = false;
                break;
            }
        }
        if(tf)
            result += 1;
    }
    
    return result;
}

