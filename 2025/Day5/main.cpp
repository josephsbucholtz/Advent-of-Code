#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <unordered_set>


class Cafeteria
{
public:
    long long avaiable {};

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
                ingredients_.push_back(std::stoll(line));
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
        long long start {};
        long long end {};
        if (iss >> start >> end)
        {
            std::pair<long long, long long> range(start, std::abs(end));
            ranges_.push_back(range);
        }

    }


    void solve()
    {
        for (const auto& ingredient : ingredients_)
        {

            for (const auto& range : ranges_)
            {
                if (ingredient >= range.first && ingredient <= range.second)
                {
                    avaiable++;
                    break;
                }
            }

        }
    }

    void considered_fresh()
    {
        for (const auto& range : ranges_)
        {
            std::cout << "Processing range: " << range.first << " " << range.second << "\n";
            considered_fresh_ += (range.second - range.first + 1);
        }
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

    long long considered_fresh_count() const
    {
        return considered_fresh_;
    }

private:
    std::vector<std::pair<long long, long long>> ranges_;
    std::vector<long long> ingredients_;
    long long considered_fresh_ {};

};


int main()
{
    Cafeteria cafeteria;

    // PART ONE
    // cafeteria.solve();
    // PART TWO
    cafeteria.considered_fresh();

    std::cout << "Available ingredients: " << cafeteria.avaiable << "\n";
    std::cout << "Considered fresh ingredients: " << cafeteria.considered_fresh_count() << "\n";
    return 0;
}