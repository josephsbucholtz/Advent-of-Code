#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>


class Cafeteria
{
public:
    long avaiable {};

public:

    Cafeteria()
    {
        std::string line {};
        // std::ifstream file("input.txt");
        std::ifstream file("sample.txt");

        bool flag  { false };
        while (std::getline(file, line))
        {
            if (line.empty())
            {
                flag = true;
                continue;
            }

            if (flag)
            {
                ingredients_.push_back(std::stol(line));
            }
            else
            {
                processRange(line);
            }
        }
    }

    void processRange(const std::string& line)
    {
        std::istringstream iss(line);
        long start {};
        long end {};
        if (iss >> start >> end)
        {
            std::pair<long, long> range(start, std::abs(end));
            ranges_.push_back(range);
        }

    }


    void solve()
    {


    }

    void printRanges() const
    {
        for (const auto& range : ranges_)
        {
            std::cout << range.first << " " << range.second << "\n";
        }
    }

    void printIngredients() const
    {
        for (const auto& ingredient : ingredients_)
        {
            std::cout << ingredient << "\n";
        }
    }

private:
    std::vector<std::pair<long, long>> ranges_;
    std::vector<long> ingredients_;

};


int main()
{
    Cafeteria cafeteria;

    cafeteria.solve();
    cafeteria.printRanges();


    return 0;
}