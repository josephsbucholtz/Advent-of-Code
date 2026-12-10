#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>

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
        std::ifstream file("test.txt");
        // std::ifstream file("input.txt");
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
        // PART ONE
        long long threshold { input_.start + input_.length };
        long long offset { 0 };

        // PART TWO
        // long long offset { 100000000000000 };
        // long long threshold { input_.start + offset + input_.length };

        long long it_start { 0 };
        long long it_end { 1 };

        while (password_.size() < threshold)
        {
            if (it_start + it_end >= threshold)
            {
                it_end = threshold - it_start;
            }

            std::string segment { password_.substr(it_start, it_end) };

            std::reverse(segment.begin(), segment.end());
            
            password_ += segment;

            ++it_start;
            ++it_end;
        }

        std::cout << password_.substr(input_.start + offset - 1, input_.length) << std::endl;
    }

    Input getInput() const
    {
        return input_;
    }

    void printPassword() const
    {
        std::cout << password_ << std::endl;
    }

private:
    Input input_ {};
    std::string password_ {};
};

int main() 
{
    WordPass wordPass;

    wordPass.solve();

    return 0;
}