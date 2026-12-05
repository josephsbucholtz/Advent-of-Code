#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>
#include <algorithm>
#include <vector>


int main()
{
    std::string program {};
    std::string pattern { "roygbv" };

    std::ifstream input("input.txt");
    if (input.is_open()) 
    {
        std::getline(input, program);
    }
    input.close();

    // PART ONE
    size_t pattern_it {1};
    size_t distance_unsorted {};

    for (size_t i {}; i < program.length(); ++i) 
    {
        while (pattern[pattern_it] != program[i])
        {
            pattern_it = (pattern_it + 1) % pattern.length();
            distance_unsorted++;
        }

        pattern_it = (pattern_it + 1) % pattern.length();
        distance_unsorted++;
    }

    // END OF PART ONE


    // PART TWO
    std::unordered_map<char, char> char_to_value
    {
       {'r', 'a'},
       {'v', 'b'},
       {'b', 'c'},
       {'g', 'd'},
       {'y', 'e'},
       {'o', 'f'}
    };

    for (int i {}; i < program.length(); ++i) 
    {
        program[i] = char_to_value[program[i]];
    }
    for (char &c : pattern)
    {
        c = char_to_value[c];
    }

    std::sort(program.begin(), program.end());

    size_t distance_sorted {};
    pattern_it = 1;
    for (size_t i {}; i < program.length(); ++i) 
    {
        while (pattern[pattern_it] != program[i])
        {
            pattern_it = (pattern_it + 1) % pattern.length();
            distance_sorted++;
        }

        pattern_it = (pattern_it + 1) % pattern.length();
        distance_sorted++;
    }

    // END OF PART TWO

    std::cout << distance_unsorted << std::endl;
    std::cout << distance_sorted << std::endl;

    return 0;
}
