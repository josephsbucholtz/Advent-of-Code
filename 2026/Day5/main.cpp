#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <unordered_set>

class FancyMicrowave
{
public:
    FancyMicrowave() 
    {
        // Read input file
        std::string input {};
        std::ifstream file("test.txt");
        // std::ifstream file("input.txt");
        if (file.is_open())
        {
            while (std::getline(file, input))
            {
                buttons_.push_back(input);
            }
        }
        file.close();

    }


    void solve() 
    {

    }


    int getTotalSum() const
    {
        return total_sum_;
    }

private:
    std::unordered_set<int> distinct_values_ {};
    std::vector<std::string> buttons_ {};
    int total_sum_ {};

};


int main()
{
    FancyMicrowave microwave;

    microwave.solve();


    std::cout << "Total sum: " << microwave.getTotalSum() << std::endl;

    return 0;
}