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
        // std::ifstream file("sample.txt");
        std::ifstream file("input.txt");

        Rotation rotation {};
        while (std::getline(file, line))
        {
            rotation.first = line.at(0);
            rotation.second = std::stoi(line.substr(1));
            rotations_.push_back(rotation);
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
            {
                ++passcode_;
            }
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

    dial.solve();
    dial.printPasscode();

    return 0;
}