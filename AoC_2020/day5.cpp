#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <unordered_set>

std::pair<int, int> get_seat(std::string boarding_pass);

int main()
{
    std::ifstream input("inputs/day5.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day5.txt\n";
        return 1;
    }
    
    std::vector<std::string> boarding_passes;
    
    std::string line;
    while (std::getline (input,line))
        boarding_passes.push_back(line);
            
    int result1 = 0;
    int result2 = 0;
    
    for(int i = 0; i < boarding_passes.size(); ++i)
    {
        std::pair<int, int> seat_number = get_seat(boarding_passes.at(i));
        int seatID = seat_number.first * 8 + seat_number.second;
        if(seatID > result1)
            result1 = seatID;
    }
    
    std::vector<int> seatIDs;
    for(int i = 0; i < boarding_passes.size(); ++i)
        seatIDs.push_back(get_seat(boarding_passes.at(i)).first * 8 + get_seat(boarding_passes.at(i)).second);
    
    std::sort(seatIDs.begin(), seatIDs.end());
        
    for(int i = 1; i < seatIDs.size(); ++i)
        if(seatIDs.at(i)-2 == seatIDs.at(i-1))
            result2 = seatIDs.at(i)-1;
     
    std::cout << result1 << std::endl;
    std::cout << result2 << std::endl;
}

std::pair<int, int> get_seat(std::string boarding_pass)
{
    int lower_limit = 0;
    int upper_limit = 127;
    
    for(int i = 0; i < 7; ++i)
    {
        if(boarding_pass.at(i) == 'F')
            upper_limit = (lower_limit+upper_limit)/2;
        else if (boarding_pass.at(i) == 'B')
            lower_limit = (lower_limit+upper_limit+1)/2;
    }
    int row = lower_limit;
    
    lower_limit = 0;
    upper_limit = 7;
    
    for(int i = 0; i < 3; ++i)
    {
        if(boarding_pass.at(i+7) == 'L')
            upper_limit = (lower_limit+upper_limit)/2;
        else if(boarding_pass.at(i+7) == 'R')
            lower_limit = (lower_limit+upper_limit+1)/2;
    }
    int column = lower_limit;
        
    return std::make_pair(row,column);
}
