#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <set>

void play_one_round(std::vector<int> &player_one_deck, std::vector<int> &player_two_deck, bool player_one_won);
bool recursive_combat(std::vector<int> &player_one_deck, std::vector<int> &player_two_deck);
int winner_score(std::vector<int> winner);

int main()
{
    std::ifstream input("inputs/day22.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day22.txt\n";
        return 1;
    }
    std::vector<int> starting_decks[2];
    int player = -1;
    for(std::string line; std::getline(input, line);)
    {
        if(line == "Player 1:" || line == "Player 1:\r")
            player = 0;
        else if(line == "Player 2:" || line == "Player 2:\r")
            player = 1;
        else if(player >= 0 && !line.empty() && line != "\r")
            starting_decks[player].push_back(std::stoi(line));
    }
    if(starting_decks[0].empty() || starting_decks[1].empty())
        return 1;

    auto player_one_deck = starting_decks[0];
    auto player_two_deck = starting_decks[1];

    while(player_one_deck.size() != 0 and player_two_deck.size() != 0)
    {
        bool player_one_won;
        
        if(player_one_deck.at(0) > player_two_deck.at(0))
            player_one_won = true;
        else
            player_one_won = false;
        
        play_one_round(player_one_deck, player_two_deck, player_one_won);
    }
    
    std::vector<int> winner;
    
    if(player_one_deck.size() > player_two_deck.size())
        winner = player_one_deck;
    else
        winner = player_two_deck;
    
    std::cout << "part 1: " << winner_score(winner) << std::endl;

    
    player_one_deck = starting_decks[0];
    player_two_deck = starting_decks[1];

    bool player_one_won = recursive_combat(player_one_deck, player_two_deck);
        
    if(player_one_won)
        winner = player_one_deck;
    else
        winner = player_two_deck;
    
    std::cout << "part 2: " << winner_score(winner) << std::endl;;
}

void play_one_round(std::vector<int> &player_one_deck, std::vector<int> &player_two_deck, bool player_one_won)
{
    std::vector<int> player_one_deck_changes;
    std::vector<int> player_two_deck_changes;
    
    for(int i = 1; i < player_one_deck.size(); ++i)
        player_one_deck_changes.push_back(player_one_deck.at(i));
    for(int i = 1; i < player_two_deck.size(); ++i)
        player_two_deck_changes.push_back(player_two_deck.at(i));
    
    if(player_one_won)
    {
        player_one_deck_changes.push_back(player_one_deck.at(0));
        player_one_deck_changes.push_back(player_two_deck.at(0));
    }
    else
    {
        player_two_deck_changes.push_back(player_two_deck.at(0));
        player_two_deck_changes.push_back(player_one_deck.at(0));
    }
    
    player_one_deck = player_one_deck_changes;
    player_two_deck = player_two_deck_changes;
}
                                 
bool recursive_combat(std::vector<int> &player_one_deck, std::vector<int> &player_two_deck)
{
    std::set<std::pair<std::vector<int>, std::vector<int>>> previous_deck_configurations;

    while(player_one_deck.size() != 0 and player_two_deck.size() != 0)
    {
/*
        std::cin.get();
        for(int i = 0; i < player_one_deck.size(); ++i)
        {
            std::cout << player_one_deck.at(i) << ", ";
        }
        std::cout << std::endl;
        for(int i = 0; i < player_two_deck.size(); ++i)
        {
            std::cout << player_two_deck.at(i) << ", ";
        }
        std::cout << std::endl;
*/
        
        if(previous_deck_configurations.find(std::make_pair(player_one_deck, player_two_deck)) != previous_deck_configurations.end())
        {
//            std::cout << "repeated deck states, player 1 wins" << std::endl;
            
            return true;
        }
        previous_deck_configurations.insert(std::make_pair(player_one_deck, player_two_deck));
        
        if(player_one_deck.at(0) <= player_one_deck.size()-1 and player_two_deck.at(0) <= player_two_deck.size()-1)
        {
//            std::cout << "recursive game activated" << std::endl;
            
            std::vector<int> player_one_deck_copy;
            std::vector<int> player_two_deck_copy;
            for(int i = 1; i <= player_one_deck.at(0); ++i)
            {
                player_one_deck_copy.push_back(player_one_deck.at(i));
            }
            for(int i = 1; i <= player_two_deck.at(0); ++i)
            {
                player_two_deck_copy.push_back(player_two_deck.at(i));
            }
            
            bool player_one_won = recursive_combat(player_one_deck_copy, player_two_deck_copy);
            
/*
            std::cout << "recursive game ended,";
            if(player_one_won)
            {
                std::cout << " player 1 won" << std::endl;
            }
            else
            {
                std::cout << "player 2 won" << std::endl;
            }
*/

            play_one_round(player_one_deck, player_two_deck, player_one_won);
        }
        else
        {
            bool player_one_won;
            
            if(player_one_deck.at(0) > player_two_deck.at(0))
                player_one_won = true;
            else
                player_one_won = false;
            
            play_one_round(player_one_deck, player_two_deck, player_one_won);
        }
    }
    
    if(player_one_deck.size() > player_two_deck.size())
        return true;
    else
        return false;
}

int winner_score(std::vector<int> winner)
{
    int result = 0;
    
    for(int i = 0; i < winner.size(); ++i)
        result += winner.at(i) * (winner.size()-i);
    
    return result;
}
