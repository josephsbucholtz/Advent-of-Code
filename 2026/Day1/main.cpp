#include <iostream>
#include <unordered_map>
#include <fstream>
#include <string>
#include <vector>
#include <climits>

int main ()
{
    std::unordered_map<int, int> counter {};
    
    // PART ONE 
    std::vector<std::pair<int, int>> max_values {{0,0}};

    // PART TWO
    std::vector<std::pair<int, int>> min_values {{INT_MAX, INT_MAX}};
    
    std::ifstream input("input.txt");
    std::string x; 

    while (std::getline(input, x))
    {
        int num = std::stoi(x);
        counter[num]++;
    }
    
    for (const auto& pair : counter)
    {
        // PART ONE
        if (pair.second >= max_values.back().second)
        {
            max_values.push_back({pair.first, pair.second});
        }

        // PART TWO
        if (pair.second <= min_values.back().second)
        {
            min_values.push_back({pair.first, pair.second});
        }
    }

    size_t size { max_values.size() };
    int result = max_values[size - 1].first * max_values[size - 2].first * max_values[size - 3].first;
    std::cout << "MAX Result: " << result << std::endl;

    size_t min_size { min_values.size() };
    int min_result = min_values[min_size - 1].first * min_values[min_size - 2].first * min_values[min_size - 3].first;
    std::cout << "MIN Result: " << min_result << std::endl;
    

    return 0;
}