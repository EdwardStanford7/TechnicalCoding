#include <string>
#include <fstream>
#include <iostream>

long long int transform_number(long long int value, long long int subject_number);

int main()
{
    // Initialize all starting information
    
    std::ifstream input("inputs/day25.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day25.txt\n";
        return 1;
    }
    long long int cards_public_key;
    long long int doors_public_key;
    if(!(input >> cards_public_key >> doors_public_key))
        return 1;
    long long int cards_loop_size = 0;
    long long int doors_loop_size = 0;
    long long int encryption_key;
    long long int value = 1;
    long long int subject_number = 7;
    
    // Calculate the loop size of the card and the door
    
    long long int num_loops = 0;
    while(cards_loop_size == 0)
    {
        ++num_loops;
        value = transform_number(value, subject_number);
        if(value == cards_public_key)
            cards_loop_size = num_loops;
    };
    
    value = 1;
    
    num_loops = 0;
    while(doors_loop_size == 0)
    {
        ++num_loops;
        value = transform_number(value, subject_number);
        if(value == doors_public_key)
            doors_loop_size = num_loops;
    };
    
    // Calculate encryption key
    
    value = 1;
    
    for(long long int i = 0; i < cards_loop_size; ++i)
    {
        value = transform_number(value, doors_public_key);
    }
    encryption_key = value;
    
    value = 1;
    
    for(long long int i = 0; i < cards_loop_size; ++i)
    {
        value = transform_number(value, doors_public_key);
    }
    
    // Check if answer is correct and return either the answer or an error message
    
    if(value != encryption_key)
    {
        std::cout << "Encryption keys do not match" << std::endl;
        return 1;
    }
    else
    {
        std::cout << "The encpryption key is: " << encryption_key << std::endl;
    }
}

long long int transform_number(long long int value, long long int subject_number)
{
    value *= subject_number;
    value %= 20201227;
    return value;
}
