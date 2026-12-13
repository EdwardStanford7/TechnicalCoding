#include <string>
#include <fstream>
#include <iostream>
#include <vector>

class Tiles {
public:
    Tiles(std::vector<std::string> input)
    {
        unsigned long max_floor_radius = 0;
        
        for(int i = 0; i < input.size(); ++i)
        {
            std::vector<int> instruction = parse_input(input.at(i));
            instructions.push_back(instruction);
            
            if(instruction.size() > max_floor_radius)
            {
                max_floor_radius = instruction.size();
            }
        }
        
//hexagonal board represented by a 2D vector where only the even indices are used in the inner vector for the outer vector indices that are even and only the odd indices are used in the inner vector for the outer vector indices that are odd.
        for(int i = 0; i < max_floor_radius*2+1; ++i)
        {
            floor.push_back({});
            for(int j = 0; j < max_floor_radius*4+1; ++j)
            {
                if(i % 2 == 0)
                {
                    if(j % 2 == 0)
                    {
                        floor.at(i).push_back("white");
                    }
                    else
                    {
                        floor.at(i).push_back("error");
                    }
                }
                else if(i % 2 != 0)
                {
                    if(j % 2 != 0)
                    {
                        floor.at(i).push_back("white");
                    }
                    else
                    {
                        floor.at(i).push_back("error");
                    }
                }
                else
                {
                    floor.at(i).push_back("error");
                }
            }
        }
        
        starting_tile.first = max_floor_radius+1;
        starting_tile.second = max_floor_radius*2+1;
    }
    
    int finish_floor_with_instructions()
    {
        for(int i = 0; i < instructions.size(); ++i)\
        {
            flip_tile(instructions.at(i));
        }
        
        return count_total_black_tiles();
    }
    
    int finish_floor_by_rules(int num_days)
    {
        //abort();
        expand_floor();
        //abort();
        for(int i = 0; i < num_days; ++i)
        {
            expand_floor();
            do_one_day();
            
            /*
            if((i+1) % 10 == 0)
            {
                std::cout << count_total_black_tiles() << std::endl;
            }
           // from the test input, something is going wrong after day 40
             */
        }
        
        return count_total_black_tiles();
    }
    
private:
    std::vector<std::vector<int>> instructions {};
    std::vector<std::vector<std::string>> floor {};
    std::pair<unsigned long, unsigned long> starting_tile;
    
    std::vector<int> parse_input(std::string input)
    {
        std::vector<int> instruction {};
        
        for(int j = 0; j < input.size(); ++j)
        {
            if(input.at(j) == 'n')
            {
                ++j;
                if(input.at(j) == 'e')
                {
                    instruction.push_back(1);
                }
                else if(input.at(j) == 'w')
                {
                    instruction.push_back(6);
                }
            }
            else if(input.at(j) == 'e')
            {
                instruction.push_back(2);
            }
            else if(input.at(j) == 's')
            {
                ++j;
                if(input.at(j) == 'e')
                {
                    instruction.push_back(3);
                }
                else if(input.at(j) == 'w')
                {
                    instruction.push_back(4);
                }
            }
            else if(input.at(j) == 'w')
            {
                instruction.push_back(5);
            }
        }
        return instruction;
    }
    
    void flip_tile(std::vector<int> instruction)
    {
        std::pair<int,int> position = starting_tile;
        for(int i = 0; i < instruction.size(); ++i)
        {
            if(instruction.at(i) == 1)
            {
                position.first += 1;
                position.second += 1;
            }
            else if(instruction.at(i) == 2)
            {
                position.second += 2;
            }
            else if(instruction.at(i) == 3)
            {
                position.first -= 1;
                position.second += 1;
            }
            else if(instruction.at(i) == 4)
            {
                position.first -= 1;
                position.second -= 1;
            }
            else if(instruction.at(i) == 5)
            {
                position.second -= 2;
            }
            else if(instruction.at(i) == 6)
            {
                position.first += 1;
                position.second -= 1;
            }
        }
        if(floor.at(position.first).at(position.second) == "white")
        {
            floor.at(position.first).at(position.second) = "black";
        }
        else if(floor.at(position.first).at(position.second) == "black")
        {
            floor.at(position.first).at(position.second) = "white";
        }
        else if(floor.at(position.first).at(position.second) == "error")
        {
            std::cout << "it hit a spot it wasn't supposed to hit" << std::endl;
            abort();
        }
    }
    
    void do_one_day()
    {
        std::vector<std::vector<std::string>> changed_floor = floor;
        
        for(int i = 1; i < floor.size()-1; ++i)
        {
            for(int j = 2; j < floor.at(i).size()-2; ++j)
            {
                if(floor.at(i).at(j) == "black")
                {
                    int num_adjacent_blacks = count_adjacent_blacks(i,j);
                    
                    if(num_adjacent_blacks == 0)
                    {
                        changed_floor.at(i).at(j) = "white";
                    }
                    else if(num_adjacent_blacks > 2)
                    {
                        changed_floor.at(i).at(j) = "white";
                    }
                }
                else if(floor.at(i).at(j) == "white")
                {
                    int num_adjacent_blacks = count_adjacent_blacks(i,j);

                    if(num_adjacent_blacks == 2)
                    {
                        changed_floor.at(i).at(j) = "black";
                    }
                }
            }
        }
        
        floor = changed_floor;
    }
    
    void expand_floor()
    {
        std::vector<std::vector<std::string>> changed_floor {};
        
        changed_floor.push_back({});
        for(int i = 0; i < floor.at(0).size()+6; ++i)
        {
            if(i % 2 == 0)
            {
                changed_floor.at(0).push_back("white");
            }
            else
            {
                changed_floor.at(0).push_back("error");
            }
        }
        
        for(int i = 1; i < floor.size()+1; ++i)
        {
            changed_floor.push_back({});
            
            if(i % 2 == 0)
            {
                changed_floor.at(i).push_back("white");
                changed_floor.at(i).push_back("error");
                changed_floor.at(i).push_back("white");
            }
            else
            {
                changed_floor.at(i).push_back("error");
                changed_floor.at(i).push_back("white");
                changed_floor.at(i).push_back("error");
            }
            
            for(int j = 0; j < floor.at(0).size(); ++j)
            {
                changed_floor.at(i).push_back(floor.at(i-1).at(j));
            }
            
            if(i % 2 == 0)
            {
                changed_floor.at(i).push_back("white");
                changed_floor.at(i).push_back("error");
                changed_floor.at(i).push_back("white");
            }
            else
            {
                changed_floor.at(i).push_back("error");
                changed_floor.at(i).push_back("white");
                changed_floor.at(i).push_back("error");
            }
        }
        
        changed_floor.push_back(changed_floor.at(0));
        
        floor = changed_floor;
    }
    
    int count_adjacent_blacks(int i, int j)
    {
        if(floor.at(i).at(j) == "error")
        {
            std::cout << floor.at(i).at(j) << " in count adjacent blacks method" << std::endl;
            abort();
        }
        
        int num_adjacent_blacks = 0;
        
        if(floor.at(i+1).at(j+1) == "black")
        {
            ++num_adjacent_blacks;
        }
        if(floor.at(i).at(j+2) == "black")
        {
            ++num_adjacent_blacks;
        }
        if(floor.at(i-1).at(j+1) == "black")
        {
            ++num_adjacent_blacks;
        }
        if(floor.at(i-1).at(j-1) == "black")
        {
            ++num_adjacent_blacks;
        }
        if(floor.at(i).at(j-2) == "black")
        {
            ++num_adjacent_blacks;
        }
        if(floor.at(i+1).at(j-1) == "black")
        {
            ++num_adjacent_blacks;
        }
        
        return num_adjacent_blacks;
    }
    
    int count_total_black_tiles()
    {
        int num_black_tiles = 0;
        for(int i = 0; i < floor.size(); ++i)
        {
            for(int j = 0; j < floor.at(i).size(); ++j)
            {
                if(floor.at(i).at(j) == "black")
                {
                    ++num_black_tiles;
                }
            }
        }
        return num_black_tiles;
    }
    
};

int main()
{
    std::ifstream input("inputs/day24.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day24.txt\n";
        return 1;
    }
    std::string line;
    
    std::vector<std::string> instructions;
    
    while(std::getline(input, line))
        instructions.push_back(line);
    
/*test, shoud return 10 for part 1, and 2208 for part 2
    instructions = {
        "sesenwnenenewseeswwswswwnenewsewsw",
        "neeenesenwnwwswnenewnwwsewnenwseswesw",
        "seswneswswsenwwnwse",
        "nwnwneseeswswnenewneswwnewseswneseene",
        "swweswneswnenwsewnwneneseenw",
        "eesenwseswswnenwswnwnwsewwnwsene",
        "sewnenenenesenwsewnenwwwse",
        "wenwwweseeeweswwwnwwe",
        "wsweesenenewnwwnwsenewsenwwsesesenwne",
        "neeswseenwwswnwswswnw",
        "nenwswwsewswnenenewsenwsenwnesesenew",
        "enewnwewneswsewnwswenweswnenwsenwsw",
        "sweneswneswneneenwnewenewwneswswnese",
        "swwesenesewenwneswnwwneseswwne",
        "enesenwswwswneneswsenwnewswseenwsese",
        "wnwnesenesenenwwnenwsewesewsesesew",
        "nenewswnwewswnenesenwnesewesw",
        "eneswnwswnwsenenwnwnwwseeswneewsenese",
        "neswnwewnwnwseenwseesewsenwsweewe",
        "wseweeenwnesenwwwswnew"
    };
 */
 
    Tiles lobby_floor = Tiles(instructions);
    int result = lobby_floor.finish_floor_with_instructions();
    std::cout << result << std::endl;
    
    //problem is unclear, i think part 2 starts with the leftover board from part one right?
    
    result = lobby_floor.finish_floor_by_rules(100);
    std::cout << result << std::endl;
}
