#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_set>

bool is_part_one_valid(std::vector<std::string> passport);
bool is_part_two_valid(std::vector<std::string> passport);


int main()
{
    std::ifstream input("inputs/day4.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day4.txt\n";
        return 1;
    }
   
    std::vector<std::vector<std::string>> passports;
    
    std::string line;
    int n = 0;
    passports.push_back({});
    while(std::getline (input,line))
    {
        if(line == "")
        {
            passports.push_back({});
            n += 1;
        }
        std::stringstream ss (line);
        std::string word;
        while(std::getline(ss, word,' '))
        {
            passports.at(n).push_back(word);
        }
    }
    
    int result1 = 0;
    int result2 = 0;

    for(int i = 0; i < passports.size(); ++i)
    {
        if(is_part_one_valid(passports.at(i)))
        {
            result1 += 1;
            if(is_part_two_valid(passports.at(i)))
                result2 += 1;
        }
    }
    std::cout << result1 << std::endl;
    std::cout << result2 << std::endl;
}

bool is_part_one_valid(std::vector<std::string> passport)
{
    std::unordered_set<std::string> unordered_passport;
    for(int i = 0; i < passport.size(); ++i)
        unordered_passport.insert(passport.at(i).substr(0,3));
    
    if(unordered_passport.find("byr") != unordered_passport.end())
        if(unordered_passport.find("iyr") != unordered_passport.end())
            if(unordered_passport.find("eyr") != unordered_passport.end())
                if(unordered_passport.find("hgt") != unordered_passport.end())
                    if(unordered_passport.find("hcl") != unordered_passport.end())
                        if(unordered_passport.find("ecl") != unordered_passport.end())
                            if(unordered_passport.find("pid") != unordered_passport.end())
                                return true;
    return false;
}
               
bool is_part_two_valid(std::vector<std::string> passport)
{
    std::vector<std::string> passport_no_cid;
    for(int i = 0; i < passport.size(); ++i)
    {
        if(passport.at(i).substr(0,3) != "cid")
            passport_no_cid.push_back(passport.at(i));
    }
    std::sort(passport_no_cid.begin(), passport_no_cid.end());
    
    std::unordered_set<std::string> eye_colors {"amb","blu","brn","gry","grn","hzl","oth"};
    std::unordered_set<char> hcl_characters {'0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f'};
     
        {
            std::stringstream field(passport_no_cid.at(0).substr(4));
            int x = 0;
            field >> x;
            if(x < 1920 or x > 2002)
                return false;
        }
        {
            std::string eye_color = passport_no_cid.at(1).substr(4);
            if(eye_colors.find(eye_color) == eye_colors.end())
                return false;
        }
        {
            std::stringstream field(passport_no_cid.at(2).substr(4));
            int x = 0;
            field >> x;
            if(x < 2020 or x > 2030)
                return false;
        }
        {
            if(passport_no_cid.at(3).at(4) != '#')
                return false;
            std::string field = passport_no_cid.at(3).substr(5);
            if(field.size() != 6)
                return false;
            for(int j = 0; j < 6; ++j)
            {
                if(hcl_characters.find(field.at(j)) == hcl_characters.end())
                    return false;
            }
        }
        {
            std::stringstream field(passport_no_cid.at(4).substr(4, passport_no_cid.at(4).size()-2));
            int x = 0;
            field >> x;
            
            std::string unit = passport_no_cid.at(4).substr(passport_no_cid.at(4).size()-2);
            if(unit != "cm")
            {
                if(unit != "in")
                    return false;
                else if(x < 59 or x > 76)
                    return false;
            }
            else if(x < 150 or x > 193)
                return false;
        }
        {
            std::stringstream field(passport_no_cid.at(5).substr(4));
            int x = 0;
            field >> x;
            if(x < 2010 or x > 2020)
                return false;
        }
        {
            if(passport_no_cid.at(6).length() != 13)
                return false;
        }
    return true;
}
