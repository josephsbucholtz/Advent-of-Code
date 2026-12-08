#include <unordered_map>
#include <string>
#include <utility>
#include <iostream>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <sstream>
#include <unordered_set>
#include <queue>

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
                std::string pair { tokens.at(3) + " " + tokens.at(5) };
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
        
        std::istringstream stream(start.second);
        std::vector<std::string> neighbors;

        std::string nei;
        while (stream >> nei) {
            neighbors.push_back(nei);
        }

        stream.clear();

        // BFS TO FIND ALL USEFUL NODES
        std::queue<ID> queue;
        queue.push(neighbors.at(0));
        queue.push(neighbors.at(1));
        m_useful.insert("SHOVEL");
        m_useful.insert(neighbors.at(0));
        m_useful.insert(neighbors.at(1));

        neighbors.clear();

        while (!queue.empty())
        {
            ID current = queue.front();
            queue.pop();

            auto it { m_graph.find(current) };

            stream.str(it->second.second);

            std::string nei;
            while (stream >> nei) {
                neighbors.push_back(nei);
            }

            for (const auto& nei : neighbors)
            {
                if (m_useful.find(nei) == m_useful.end())
                {
                    queue.push(nei);
                    m_useful.insert(nei);
                }
            }

            neighbors.clear();
            stream.clear();
        }


        // PRUNE UNNECESSARY NODES FROM THE GRAPH
        for (auto it = m_graph.begin(); it != m_graph.end();)
        {
            if (m_useful.find(it->first) == m_useful.end())
            {
                it = m_graph.erase(it);
            }
            else
            {
                ++it;
            }
        }

    }

    void solve()
    {
        auto it { m_useful.begin() };

        while (m_useful.size() > 0)
        {
            ID current = *it;
            std::string& neighbor { m_graph.at(current).second };

            if (m_processed.find(current) != m_processed.end())
            {
                it = m_useful.erase(it);
            }
            
            if (neighbor == "")
            {
                m_processed.insert(current);
                it = m_useful.erase(it);
            }

            std::istringstream stream(neighbor);
            std::vector<std::string> neighbors;

            std::string nei;
            while (stream >> nei) {
                neighbors.push_back(nei);
            }

            // PROCESS CURR NODE IF 2 NEI ARE PROCESSED (BETWEEN PART)
            if (neighbor.size() == 2)
            {
                if (m_graph.at(neighbors.at(0)).second == "" && m_graph.at(neighbors.at(1)).second == "")
                {
                    int x1 { m_graph.at(neighbors.at(0)).first.first };
                    int y1 { m_graph.at(neighbors.at(0)).first.second };
                    int x2 { m_graph.at(neighbors.at(1)).first.first };
                    int y2 { m_graph.at(neighbors.at(1)).first.second };

                    m_graph.at(current).first.first = (x1 + x2) / 2;
                    m_graph.at(current).first.second = (y1 + y2) / 2;

                    m_graph.at(current).second = "";
                    m_processed.insert(current);
                    it = m_useful.erase(it);
                }

            } 
            
            // PROCESS CURR NODE IF NEI IS PROCESSED (ADD)
            else if (neighbor.size() == 1) {
                if (m_graph.at(neighbors.at(0)).second == "")
                {
                    int x1 { m_graph.at(neighbors.at(0)).first.first };
                    int y1 { m_graph.at(neighbors.at(0)).first.second };

                    m_graph.at(current).first.first += x1;
                    m_graph.at(current).first.second += y1;

                    m_graph.at(current).second = "";
                    m_processed.insert(current);
                    it = m_useful.erase(it);
                }
            }
            else{
                ++it;
            }

            neighbors.clear();
            stream.clear();

            // LOOP BACK TO BEGINNING UNTIL ALL NODES ARE PROCESSED
            if (it == m_useful.end())
            {
                it = m_useful.begin();
            }
        }
    }


    void printGraph()
    {
        for (const auto& [id, data] : m_graph)
        {
            std::cout << id << ": (" << data.first.first << ", " << data.first.second << ") -> " << data.second << std::endl;
        }
    }

    void printUseful()
    {
        for (const auto& id : m_useful)
        {
            std::cout << id << std::endl;
        }
    }

    size_t usefulSize() const
    {
        return m_useful.size();
    }


private:

    std::unordered_map<ID, std::pair<Point, ID>> m_graph {};
    std::unordered_set<ID> m_useful {};
    std::unordered_set<ID> m_processed {};
};

int main() 
{
    ShovelMap shovelMap;

    shovelMap.solve();

    shovelMap.printGraph();

    return 0;
}