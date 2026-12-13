#include <string>
#include <fstream>
#include <iostream>
#include <vector>

std::pair<int,bool> run_code (std::vector<std::string> &code);

int main()
{
    std::ifstream input("inputs/day8.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day8.txt\n";
        return 1;
    }
   
    std::vector<std::string> code;
    
    std::string line;
        
    while (std::getline (input,line))
    {
        code.push_back(line);
    }
    
    int result1 = run_code(code).first;
    std::cout << result1 << std::endl;
    
    int result2 = 0;
        
    for(int i = 0; i < code.size(); ++i)
    {
        if(code.at(i).substr(0,3) != "acc")
        {
            if(code.at(i).substr(0,3) == "nop")
            {
                code.at(i).replace(0,3, "jmp");
                std::pair<int,bool> result = run_code(code);
                
                if(result.second)
                {
                    result2 = result.first;
                    break;
                }
                
                code.at(i).replace(0,3, "nop");
            }
            
            else if(code.at(i).substr(0,3) == "jmp")
            {
                code.at(i).replace(0,3, "nop");
                std::pair<int,bool> result = run_code(code);
                
                if(result.second)
                {
                    result2 = result.first;
                    break;
                }
                
                code.at(i).replace(0,3, "jmp");
            }
        }
    }
    std::cout << result2 << std::endl;
}

std::pair<int,bool> run_code (std::vector<std::string> &code)
{
    std::vector<bool> code_used_or_not;
    
    for(int i = 0; i < code.size(); ++i)
        code_used_or_not.push_back(false);
    
    int accumulator = 0;
    
    bool tf = false;
    
    for(int i = 0; ; ++i)
    {
        if(i == code.size())
        {
            tf = true;
            break;
        }
        
        if(code_used_or_not.at(i))
            break;
        
        code_used_or_not.at(i) = true;
        
        if(code.at(i).substr(0,3) == "acc")
            accumulator += std::stoi(code.at(i).substr(4,4));
        
        else if(code.at(i).substr(0,3) == "jmp")
            i += (std::stoi(code.at(i).substr(4,4))-1);
    }
    return std::make_pair(accumulator,tf);
}

