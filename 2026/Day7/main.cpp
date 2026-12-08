#include <unordered_map>
#include <string>
#include <utility>
#include <iostream>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <sstream>

using ID = std::string;
using Point = std::pair<int, int>;

class ShovelMap
{
public:
    ShovelMap()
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

        pruneGraph();

        printGraph();
    }

    void processLine(const std::string& line)
    {
        std::istringstream stream(line);
        std::vector<std::string> tokens;

        std::string token;
        while (stream >> token) {
            tokens.push_back(token);
        }

        
        switch (tokens.size())
        {
            case 4:
            {
                std::string point = tokens.at(3);
                std::string str_point1 {};
                std::string str_point2 {};

                auto anchor {0};
                auto it {0};
                while (it < point.size())
                {
                    if (point[it] == ',')
                    {
                        str_point1 = point.substr(anchor, it - anchor);
                        anchor = it + 1;
                    }

                    ++it;
                }
                str_point2 = point.substr(anchor, it - anchor);

                Point point1 {std::stoi(str_point1), std::stoi(str_point2)};

                m_graph[tokens.at(0)] = {point1, ""};
                break;
            }
            
            case 5:
            {
                std::string difference = tokens.at(2);
                std::string str_diff1 {};
                std::string str_diff2 {};

                auto anchor {0};
                auto it {0};
                while (it < difference.size())
                {
                    if (difference[it] == ',')
                    {
                        str_diff1 = difference.substr(anchor, it - anchor);
                        anchor = it + 1;
                    }

                    ++it;
                }
                str_diff2 = difference.substr(anchor, it - anchor);


                Point diff {std::stoi(str_diff1), std::stoi(str_diff2)};

                m_graph[tokens.at(0)] = {diff, tokens.at(4)};
                break;
            }

            case 6:
            {
                std::string pair { " " + tokens.at(3) + "-" + tokens.at(5) };
                m_graph[tokens.at(0)] = {Point{0.5, 0.5}, pair};
                break;
            }
            
            default:
                throw std::invalid_argument("Invalid number of tokens in line: " + line);
        }
    }


    void pruneGraph()
    {
        auto start { m_graph.at("SHOVEL")};


    }

    void solve()
    {
        return;
    }


    void printGraph()
    {
        for (const auto& [id, data] : m_graph)
        {
            std::cout << id << ": (" << data.first.first << ", " << data.first.second << ") -> " << data.second << std::endl;
        }
    }

private:

    std::unordered_map<ID, std::pair<Point, ID>> m_graph {};

};

int main() 
{
    ShovelMap shovelMap;

    shovelMap.solve();
    

    return 0;
}