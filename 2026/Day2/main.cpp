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
    std::unordered_map<char, size_t> char_to_value
    {
       {'r', 0},
       {'v', 1},
       {'b', 2},
       {'g', 3},
       {'y', 4},
       {'o', 5}
    };

    std::vector<int> program_sorted {};
    std::vector<int> pattern_values {};
    for (int i {}; i < program.length(); ++i) 
    {
        program_sorted.push_back(char_to_value[program[i]]);
    }
    for (char c : pattern)
    {
        pattern_values.push_back(char_to_value[c]);
    }

    std::sort(program_sorted.begin(), program_sorted.end());

    size_t distance_sorted {};
    pattern_it = 1;
    for (size_t i {}; i < program_sorted.size(); ++i) 
    {
        while (pattern_values[pattern_it] != program_sorted[i])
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
