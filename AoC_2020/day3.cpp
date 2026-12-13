#include <fstream>
#include <iostream>
#include <vector>
#include <string>

long long int sledding(int delta_x, int delta_y, std::vector<std::string> &grid);

int main()
{
    std::ifstream input("inputs/day3.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day3.txt\n";
        return 1;
    }
   
    std::vector<std::string> grid;
    
    std::string line;
    int count = 0;
    while (std::getline (input,line))
    {
        grid.push_back(line);
        for(int i = 0; i < 72; ++i)
            grid.at(count) += line;
        count += 1;
    }
    
    std::cout << sledding(3,1,grid) << std::endl;
    long long int result = sledding(1,1,grid)*sledding(3,1,grid)*sledding(5,1,grid)* sledding(7,1,grid)*sledding(1,2,grid);
    std::cout << result << std::endl;
}

long long int sledding(int delta_x, int delta_y, std::vector<std::string> &grid)
{
    int x = 0;
    int result = 0;
    for(int i = 0; i < grid.size(); i += delta_y)
    {
        if(grid.at(i).at(x) == '#')
            result += 1;
        x += delta_x;
    }
    return result;
}

