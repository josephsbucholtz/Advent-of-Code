#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>

class Banks 
{
public:
    long long total_joltage { 0 };

public:
    Banks()
    {
        std::string line {};
        std::ifstream file("input.txt");
        // std::ifstream file("sample.txt");
        while (std::getline(file, line))
        {
            std::vector<int> bank {};

            for (auto& c : line)
            {
                bank.push_back(static_cast<int>(c - '0'));
            }

            banks_.push_back(bank);
        }
    }

// ---------------------- PART ONE ----------------------


    void calculateLargestJoltage(const std::vector<int>& bank)
    {
        auto left { 0 };
        auto right { 1 };
        long long joltage { 0 };

        while (right < bank.size())
        {
            long long result {};

            if (bank[left] >= bank[right])
            {
                result = bank[left] * 10 + bank[right];
                ++right;
            }
            else 
            {
                result = bank[left] * 10 + bank[right];
                left = right;
                ++right;
            }

            joltage = std::max(joltage, result);
        }

        total_joltage += joltage;
    }

    void solvePartOne()
    {
        for (const auto& bank : banks_)
        {
            calculateLargestJoltage(bank);
        }
    }

// ---------------------- PART TWO ----------------------

    void calculateTwelveDigitJoltage(const std::vector<int>& bank)
    {

    }

    void solvePartTwo()
    {
        for (const auto& bank : banks_)
        {
            calculateTwelveDigitJoltage(bank);
        }
    }

private:
    std::vector<std::vector<int>> banks_;
};


int main()
{
    Banks banks;

    banks.solvePartOne();
    banks.solvePartTwo();

    std::cout << "Total Joltage: " << banks.total_joltage << std::endl;

    return 0;
}