#include <string>
#include <fstream>
#include <iostream>
#include <vector>

long long int evaluate_expression_part1_rules(std::string expression);
long long int evaluate_expression_part2_rules(std::string expression);

int main()
{
    std::ifstream input("inputs/day18.txt");
    if(!input || input.peek() == std::char_traits<char>::eof())
    {
        std::cerr << "Missing, unreadable, or empty input: inputs/day18.txt\n";
        return 1;
    }
    std::string line;
    std::vector<std::string> expressions;
    while(std::getline (input, line))
        expressions.push_back(line);
    
    long long int result = 0;
    for(int i = 0; i < expressions.size(); ++i)
        result += evaluate_expression_part1_rules(expressions.at(i));

    std::cout << result << std::endl;
    
    result = 0;
    for(int i = 0; i < expressions.size(); ++i)
        result += evaluate_expression_part2_rules(expressions.at(i));

    std::cout << result << std::endl;
}

long long int evaluate_expression_part1_rules(std::string expression)
{
    long long int result = 0;
    char current_operator = ' ';
    
    for(int i = 0; i < expression.size(); ++i)
    {
        if(expression.at(i) == ' ')
            continue;
        else if(expression.at(i) == '(')
        {
            int num_forward_perentheses = 0;
            int num_backward_perentheses = 0;
                    
            for(int j = i; j < expression.size(); ++j)
            {
                if(expression.at(j) == '(')
                    num_forward_perentheses += 1;
                else if(expression.at(j) == ')')
                    num_backward_perentheses += 1;
                
                if(num_forward_perentheses == num_backward_perentheses)
                {
                    expression.replace(i, j-i+1, std::to_string(evaluate_expression_part1_rules(expression.substr(i+1, j-i-1))));
                    --i;
                    break;
                }
            }
        }
        else if(expression.at(i) == '+')
            current_operator = '+';
        else if(expression.at(i) == '*')
            current_operator = '*';
        else
        {
            std::string number;
            for(; i < expression.size(); ++i)
            {
                if(expression.at(i) >= '0' and expression.at(i) <= '9')
                    number += expression.at(i);
                else
                {
                    break;
                }
            }
            long long int num = std::stol(number);
            
            if(result == 0)
                result = num;
            else
            {
                if(current_operator == '+')
                    result = result + num;
                else
                    result = result * num;
            }
        }
    }
    return result;
}

long long int evaluate_expression_part2_rules(std::string expression)
{
    for(int i = 0; i < expression.size(); ++i)
    {
        if(expression.at(i) == ' ')
            continue;
        else if(expression.at(i) == '(')
        {
            int num_forward_perentheses = 0;
            int num_backward_perentheses = 0;
                    
            for(int j = i; j < expression.size(); ++j)
            {
                if(expression.at(j) == '(')
                    num_forward_perentheses += 1;
                else if(expression.at(j) == ')')
                    num_backward_perentheses += 1;
                
                if(num_forward_perentheses == num_backward_perentheses)
                {
                    expression.replace(i, j-i+1, std::to_string(evaluate_expression_part2_rules(expression.substr(i+1, j-i-1))));
                    --i;
                    break;
                }
            }
        }
    }
    for(int i = 0; i < expression.size(); ++i)
    {
        if(expression.at(i) == '+')
        {
            std::string first_num = "0";
            std::string second_num = "0";
            int start_pos_to_delete = 0;
            int end_pos_to_delete = 0;
                        
            for(int j = i-2; j >= 0; --j)
            {
                if(expression.at(j) >= '0' and expression.at(j) <= '9')
                    first_num.insert(1, expression.substr(j,1));
                else
                {
                    start_pos_to_delete = j+1;
                    break;
                }
                if(j == 0)
                    start_pos_to_delete = j;
            }
            for(int j = i+2; j < expression.size(); ++j)
            {
                if(expression.at(j) >= '0' and expression.at(j) <= '9')
                    second_num += expression.substr(j,1);
                else
                {
                    end_pos_to_delete = j-1;
                    break;
                }
                if(j == expression.size()-1)
                    end_pos_to_delete = j;
            }
            
            expression.replace(start_pos_to_delete, end_pos_to_delete-start_pos_to_delete+1, std::to_string(std::stol(first_num) + std::stol(second_num)));
            
            i = start_pos_to_delete-1;
        }
    }
    for(int i = 0; i < expression.size(); ++i)
    {
        if(expression.at(i) == '*')
        {
            std::string first_num = "0";
            std::string second_num = "0";
            int start_pos_to_delete = 0;
            int end_pos_to_delete = 0;
                        
            for(int j = i-2; j >= 0; --j)
            {
                if(expression.at(j) >= '0' and expression.at(j) <= '9')
                    first_num.insert(1, expression.substr(j,1));
                else
                {
                    start_pos_to_delete = j+1;
                    break;
                }
                if(j == 0)
                    start_pos_to_delete = j;
            }
            for(int j = i+2; j < expression.size(); ++j)
            {
                if(expression.at(j) >= '0' and expression.at(j) <= '9')
                    second_num += expression.substr(j,1);
                else
                {
                    end_pos_to_delete = j-1;
                    break;
                }
                if(j == expression.size()-1)
                    end_pos_to_delete = j;
            }
            
            expression.replace(start_pos_to_delete, end_pos_to_delete-start_pos_to_delete+1, std::to_string(std::stol(first_num) * std::stol(second_num)));
                                    
            i = start_pos_to_delete-1;
        }
    }
    return std::stol(expression);
}
