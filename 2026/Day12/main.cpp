#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <unordered_map>


struct Room
{
    std::vector<std::string> recursive;
    std::vector<std::string> mundane;

};

class Schematic
{
public:
    Schematic()
    {
        std::string line {};
        // std::ifstream file("input.txt");
        std::ifstream file("sample.txt");

        char current_char {};
        std::vector<std::string> curr_recursive {};
        std::vector<std::string> curr_mundane {};

        while (std::getline(file, line))
        {
            if (line.empty()) continue;

            if (line.at(0) == 'R')
            {
                if (current_char)
                {
                    rooms_[current_char] = Room{curr_recursive, curr_mundane};
                    curr_recursive.clear();
                    curr_mundane.clear();
                }

                current_char = line.at(6);
            }

            if (line.at(0) == '#' || line.at(0) == '.')
            {
                curr_mundane.push_back(line);
            }
            else 
            {
                curr_recursive.push_back(line);
            }
        }

        if (current_char)
        {
            rooms_[current_char] = Room{curr_recursive, curr_mundane};
        }
    }


    void solve()
    {

    }

// -------- HELPER FUNCTIONS --------   

    void printRooms()
    {
        for (const auto& [key, room] : rooms_)
        {
            std::cout << "Room " << key << ":\n";
            std::cout << "Recursive:\n";
            for (const auto& line : room.recursive)
                std::cout << line << "\n";
            std::cout << "Mundane:\n";
            for (const auto& line : room.mundane)
                std::cout << line << "\n";
            std::cout << "\n";
        }
    }

private:
    std::unordered_map<char, Room> rooms_ {};

};


int main()
{
    Schematic sch;

    sch.solve();

    sch.printRooms();

    return 0;
}