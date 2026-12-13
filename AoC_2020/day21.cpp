#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>

int main()
{
    std::ifstream input("inputs/day21.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day21.txt\n";
        return 1;
    }
    std::string line;
    
    std::vector<std::string> raw_input;
        
    while(std::getline(input, line))
        raw_input.push_back(line);
    
    
/*test, should print "5"
    raw_input = {
    "mxmxvkd kfcds sqjhc nhms (contains dairy, fish)",
    "trh fvjkl sbzzf mxmxvkd (contains dairy)",
    "sqjhc fvjkl (contains soy)",
    "sqjhc mxmxvkd sbzzf (contains fish)"
    };
*/
    
    
    std::unordered_map<std::string, bool> ingredients_contain_allergens;
    std::unordered_map<std::string, std::unordered_set<std::string>> allergens_possible_ingredients;
    std::vector<std::pair<std::unordered_set<std::string>, std::unordered_set<std::string>>> all_foods;
    std::unordered_set<std::string> all_allergens;
    
    for(int i = 0; i < raw_input.size(); ++i)
    {
        all_foods.push_back({{},{}});
        std::unordered_set<std::string> ingredients;
        std::string ingredient = "";
        for(int j = 0; j < raw_input.at(i).size(); ++j)
        {
            if(raw_input.at(i).at(j) == '(')
            {
                all_foods.at(i).first = ingredients;
                std::string str_allergens = raw_input.at(i).substr(j+10, raw_input.at(i).size()-j-11);
                std::unordered_set<std::string> allergens;
                std::string allergen;
                for(int k = 0; k < str_allergens.size(); ++k)
                {
                    if(str_allergens.at(k) == ' ')
                    {
                        allergens.insert(allergen);
                        all_allergens.insert(allergen);
                        allergen = "";
                    }
                    else if(str_allergens.at(k) == ',')
                    {
                        continue;
                    }
                    else
                    {
                        allergen += str_allergens.at(k);
                    }
                }
                allergens.insert(allergen);
                all_allergens.insert(allergen);
                all_foods.at(i).second = allergens;
                break;
            }
            else if(raw_input.at(i).at(j) == ' ')
            {
                ingredients.insert(ingredient);
                ingredients_contain_allergens[ingredient] = false;
                ingredient = "";
            }
            else if(raw_input.at(i).at(j) != ' ')
            {
                ingredient += raw_input.at(i).at(j);
            }
        }
    }
    
/*make sure input is being parsed correctly
    for(int i = 0; i < all_foods.size(); ++i)
    {
        for(auto ingredient: all_foods.at(i).first)
        {
            std::cout << ingredient << " ";
        }
        for(auto allergen: all_foods.at(i).second)
        {
            std::cout << allergen << " ";
        }
        std::cout << std::endl;
    }
*/
    
    int num_known_allergens = 0;
    while(all_allergens.size() != num_known_allergens)
    {
        for(int i = 0; i < all_foods.size(); ++i)
        {
            for(auto allergen: all_foods.at(i).second)
            {
                if(allergens_possible_ingredients.find(allergen) == allergens_possible_ingredients.end())
                {
                    allergens_possible_ingredients.insert(std::make_pair(allergen, all_foods.at(i).first));
                    if(allergens_possible_ingredients.at(allergen).size() == 1)
                    {
                        num_known_allergens += 1;
                    }
                }
/*testing
                std::cout << "Row: " << i << " ";
                std::cout << allergen << ": ";
                for(auto ingredient: allergens_possible_ingredients.at(allergen))
                {
                    std::cout << ingredient << " ";
                }
                std::cout << std::endl;
*/
                if(allergens_possible_ingredients.at(allergen).size() != 1)
                {
                    for(int j = 0; j < all_foods.size(); ++j)
                    {
//                        std::cout << "Row j: " << j << std::endl;
                        if(all_foods.at(j).second.find(allergen) != all_foods.at(j).second.end())
                        {
                            std::unordered_map<std::string, std::unordered_set<std::string>> allergens_possible_ingredients_changes = allergens_possible_ingredients;
                            for(auto ingredient: allergens_possible_ingredients.at(allergen))
                            {
//                                std::cout << ingredient << " ";
                                if(ingredients_contain_allergens.at(ingredient))
                                {
                                    allergens_possible_ingredients_changes.at(allergen).erase(ingredient);
//                                    std::cout << ingredient << " was removed" << std::endl;
                                }
                                else if(all_foods.at(j).first.find(ingredient) == all_foods.at(j).first.end())
                                {
                                    allergens_possible_ingredients_changes.at(allergen).erase(ingredient);
//                                    std::cout << ingredient << " was removed" << std::endl;
                                }
                            }
                            allergens_possible_ingredients = allergens_possible_ingredients_changes;
                        }
                    }
                    if(allergens_possible_ingredients.at(allergen).size() == 1)
                    {
                        num_known_allergens += 1;
                        ingredients_contain_allergens.at(*allergens_possible_ingredients.at(allergen).begin()) = true;
                    }
                }
            }
        }
    }
    
    
/*check the logic
    std::cout << std::endl;
    for(auto ingredient: ingredients_contain_allergens)
    {
        std::cout << ingredient.first << " ";
        if(ingredient.second)
        {
            std::cout << "has an allergen";
        }
        else
        {
            std::cout << "does not have an allergen";
        }
        std::cout << std::endl;
    }
*/
    
    
    int result = 0;
    for(int i = 0; i < all_foods.size(); ++i)
    {
        for(auto ingredient: all_foods.at(i).first)
        {
            if(!ingredients_contain_allergens.at(ingredient))
            {
                result += 1;
            }
        }
    }
    std::cout << result << std::endl;
    
    std::vector<std::string> alphabetical_allergens;
    for(auto allergen: all_allergens)
    {
        alphabetical_allergens.push_back(allergen);
    }
    std::sort(alphabetical_allergens.begin(), alphabetical_allergens.end());
    
    std::string ingredients;
    for(int i = 0; i < alphabetical_allergens.size(); ++i)
    {
        if(i == 0)
        {
            ingredients += *allergens_possible_ingredients.at(alphabetical_allergens.at(i)).begin();
        }
        else
        {
            ingredients += "," + *allergens_possible_ingredients.at(alphabetical_allergens.at(i)).begin();
        }
    }
    std::cout << ingredients << std::endl;
}
