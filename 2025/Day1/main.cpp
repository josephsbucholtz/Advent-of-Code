#include <iostream>
#include <string>  
#include <vector>  
#include <algorithm>
#include <fstream>
#include <sstream>

using Rotation = std::pair<char, int>;

class Dial
{
public:
    Dial()
    {
        // READ INPUT FROM FILE
        std::string line {};
        std::ifstream file("input.txt");
        // std::ifstream file("sample.txt");

        Rotation rotation {};
        while (std::getline(file, line))
        {
            rotation.first = line.at(0);
            rotation.second = std::stoi(line.substr(1));
            rotations_.push_back(rotation);
        }
    }

    void solvePartTwo()
    {
        int dial { 50 };

        for (const auto& rotation : rotations_)
        {
            const int direction = rotation.first == 'L' ? -1 : 1;

            for (int click = 0; click < rotation.second; ++click)
            {
                dial = (dial + direction + 100) % 100;

                if (dial == 0)
                    ++passcode_;
            }
        }

    }

    void solve() 
    {
        int dial { 50 };

        for (const auto& rotation : rotations_)
        {
            if (rotation.first == 'L')
            {

                dial = (dial - rotation.second + 100) % 100;
            }

            if (rotation.first == 'R')
            {

                dial = (dial + rotation.second) % 100;
            }

            if (dial == 0)
                passcode_++;
        }
    }

    void printRotations() const
    {
        for (const auto& rotation : rotations_)
        {
            std::cout << rotation.first << ' ' << rotation.second << std::endl;
        }
    }

    void printPasscode() const
    {
        std::cout << passcode_ << std::endl;
    }

private:
    std::vector<Rotation> rotations_ {};
    int passcode_ {};

};

int main()
{
    Dial dial;
    // dial.printRotations();

    dial.solvePartTwo();
    dial.printPasscode();

    return 0;
}
