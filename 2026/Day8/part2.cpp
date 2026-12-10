#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cstdint>

struct Input
{
    std::string seed {};
    long long start {};
    int length {};
};

class WordPass
{
public:
    WordPass()
    {
        // READ INPUT FROM FILE
        std::string line {};
        // std::ifstream file("test.txt");
        std::ifstream file("input.txt");
        if (file.is_open())
        {
            while (std::getline(file, line))
            {
                processLine(line);
            }
        }

        password_ = input_.seed;
    }

    void processLine(const std::string& line)
    {
        std::istringstream stream(line);
        std::vector<std::string> tokens {};

        std::string token;
        while (stream >> token) {
            tokens.push_back(token);
        }

        if (tokens.size() == 2)
        {
            input_.seed = tokens.at(1);
        }

        if (tokens.size() == 3)
        {
            if (tokens.at(1)[0] == 's')
            {
                input_.start = std::stoul(tokens.at(2));
            }
            else
            {
                input_.length = std::stoul(tokens.at(2));
            }
        }
    }

    void solve()
    {
        constexpr long long offset = 100'000'000'000'000LL;

        const long long resultStart = input_.start + offset - 1;

        for (long long i = 0; i < input_.length; ++i)
        {
            std::cout << characterAt(resultStart + i);
        }

        std::cout << '\n';
    }


private:
    Input input_ {};
    std::string password_ {};

    static long long blockStart(long long seedLength, long long k)
    {
        // Block k starts after the seed and blocks 0 .. k - 1.
        // Use a wide intermediate so the multiplication cannot overflow
        // while the binary search is probing its upper bound.
        return static_cast<long long>(
            static_cast<long long>(seedLength) +
            (static_cast<long long>(k) * (k + 1)) / 2);
    }

    char characterAt(long long position) const
    {
        const long long seedLength =
            static_cast<long long>(input_.seed.size());

        // Positions in the seed are the recursion's base case.
        if (position < seedLength)
            return input_.seed[static_cast<std::size_t>(position)];

        /*
         * Find the block k containing position.

         * block k starts at:
         *
         * seedLength + k(k + 1) / 2
         */
        long long low = 0;
        long long high = 1;

        // Find an upper bound for the block index containing position.
        while (blockStart(seedLength, high) <= position)
            high *= 2;

        while (low < high)
        {
            const long long mid = low + (high - low + 1) / 2;

            if (blockStart(seedLength, mid) <= position)
                low = mid;
            else
                high = mid - 1;
        }

        const long long k = low;
        const long long start = blockStart(seedLength, k);
        const long long offsetInsideBlock = position - start;

        /*
         * Block k is the reverse of:
         *
         * password[k ... 2k]
         *
         * Therefore, a character at offset r in the reversed
         * block came from position 2k - r.
         */
        const long long sourcePosition =
            2 * k - offsetInsideBlock;

        return characterAt(sourcePosition);
    }
};

int main() 
{
    WordPass wordPass;

    wordPass.solve();

    return 0;
}
