#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>

class ProductIDs
{
public:
    long long invalid_count {};
    std::vector<std::string> ranges {};

    ProductIDs()
    {
        std::string line {};
        std::ifstream file("input.txt");
        // std::ifstream file("sample.txt");
        while (std::getline(file, line))
        {
            processLine(line);
        }
    }

    void processLine(const std::string& line)
    {
        auto start { 0 };
        auto end { 0 };
        std::string token {};

        while (end < line.size())
        {
            if (line[end] == ',')
            {
                token = line.substr(start, end - start);
                ranges.push_back(token);
                start = end + 1;
            }

            ++end;
        }
    }

    bool invalidId(std::string id) const
    {
        if (id.size() % 2 != 0)
        {
            return false;
        }

        auto half { id.size() / 2 };
        auto first_half { id.substr(0, half) };
        auto second_half { id.substr(half) };
        return first_half == second_half;
    }

    void checkRange(long long lower_bound, long long upper_bound)
    {
        while (lower_bound <= upper_bound)
        {
            if (invalidId(std::to_string(lower_bound)))
            {
                invalid_count += lower_bound;
            }

            ++lower_bound;
        }

    }

    void solve()
    {
        for (const auto& range : ranges)
        {
            std::string lower_bound {};
            std::string upper_bound {};
            auto i = 0;

            while (i < range.size())
            {
                if (range[i] == '-')
                {
                    lower_bound = range.substr(0, i);
                    break;
                }
                ++i;
            }
            upper_bound = range.substr(i + 1);

            if (lower_bound.at(0) == '0')
            {
                invalid_count += std::stoll(lower_bound);
                continue;
            }
            else if (upper_bound.at(0) == '0')
            {
                invalid_count += std::stoll(upper_bound);
                continue;
            }
            else
            {
                long long l = std::stoll(lower_bound);
                long long u = std::stoll(upper_bound);
                checkRange(l, u);
            }
        }
    }

    void printRanges() const
    {
        for (const auto& range : ranges)
        {
            std::cout << range << std::endl;
        }
    }

};
int main()
{
    ProductIDs productIDs {};

    productIDs.solve();
    std::cout << "Invalid count: " << productIDs.invalid_count << std::endl;

    return 0;
}