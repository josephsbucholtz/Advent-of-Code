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
using Point = std::pair<double, double>;

class ShovelMap
{
public:
    ShovelMap()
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

        // pruneGraph();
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

                Point point1 {std::stod(str_point1), std::stod(str_point2)};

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


                Point diff {std::stod(str_diff1), std::stod(str_diff2)};

                m_graph[tokens.at(0)] = {diff, tokens.at(4)};
                break;
            }

            case 6:
            {
                std::string pair { tokens.at(3) + " " + tokens.at(5) };
                m_graph[tokens.at(0)] = {Point{0.0, 0.0}, pair};
                break;
            }
            
            default:
                throw std::invalid_argument("Invalid number of tokens in line: " + line);
        }

        m_useful.insert(tokens.at(0));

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
        auto it { m_graph.begin() };
        size_t usefulCount { m_useful.size() };

        std::vector<std::string> neighbors;

        while (m_processed.size() < usefulCount && 
        m_graph.at("SHOVEL").second != ""
        )
        {
            if (m_processed.find(it->first) == m_processed.end())
            {
                std::istringstream stream{};
                stream.str(it->second.second);

                std::string nei;
                while (stream >> nei) {
                    neighbors.push_back(nei);
                }

                if (neighbors.empty())
                {
                    m_processed.insert(it->first);
                }

                if (neighbors.size() == 1)
                {
                    if (m_graph.find(neighbors.at(0)) == m_graph.end())
                    {
                        m_processed.insert(it->first);
                    }

                    if (m_processed.find(neighbors.at(0)) != m_processed.end())
                    {
                        double x1 { m_graph.at(neighbors.at(0)).first.first };
                        double y1 { m_graph.at(neighbors.at(0)).first.second };

                        m_graph.at(it->first).first.first += x1;
                        m_graph.at(it->first).first.second += y1;

                        m_graph.at(it->first).second = "";
                        m_processed.insert(it->first);
                    }

                }

                if (neighbors.size() == 2)
                {
                    if (m_graph.find(neighbors.at(0)) == m_graph.end() && m_graph.find(neighbors.at(1)) == m_graph.end())
                    {
                        m_processed.insert(it->first);
                    }

                    if (m_processed.find(neighbors.at(0)) != m_processed.end() && m_processed.find(neighbors.at(1)) != m_processed.end())
                    {
                        double x1 { m_graph.at(neighbors.at(0)).first.first };
                        double y1 { m_graph.at(neighbors.at(0)).first.second };
                        double x2 { m_graph.at(neighbors.at(1)).first.first };
                        double y2 { m_graph.at(neighbors.at(1)).first.second };

                        m_graph.at(it->first).first.first = (x1 + x2) / 2.0;
                        m_graph.at(it->first).first.second = (y1 + y2) / 2.0;

                        m_graph.at(it->first).second = "";
                        m_processed.insert(it->first);
                    }
                }

            }


            neighbors.clear();

            ++it;

            if (it == m_graph.end() )
            {
                it = m_graph.begin();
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

    void printSolve()
    {
        std::cout << "SHOVEL: "  << m_graph["SHOVEL"].first.first << ", " << m_graph["SHOVEL"].first.second << std::endl;
        std::cout << "X: "  << m_graph["X"].first.first << ", " << m_graph["X"].first.second << std::endl;
        std::cout << m_graph["X"].second << std::endl;
        std::cout << m_graph.at("QTVQCJ").first.first << ", " << m_graph.at("QTVQCJ").first.second << std::endl;
        std::cout << m_graph.at("QTVQCJ").second << std::endl;
    }


private:

    std::unordered_map<ID, std::pair<Point, ID>> m_graph {};
    std::unordered_set<ID> m_useful {};
    std::unordered_set<ID> m_processed {};
};

int main() 
{
    ShovelMap shovelMap;

    // std::cout << "Original Graph:" << std::endl;
    // shovelMap.printGraph(); 

    shovelMap.solve();
    shovelMap.printSolve();


    // std::cout << "Result: " << std::endl;
    // shovelMap.printGraph();

    return 0;
}