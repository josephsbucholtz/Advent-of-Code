#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <algorithm>
#include <stdexcept>
#include <limits>

class LightSystem
{
public:
    LightSystem()
    {
        // READ INPUT FROM FILE
        std::string input {};
        // std::ifstream file("test.txt");
        std::ifstream file("input.txt");
        if (file.is_open())
        {
            while (std::getline(file, input))
            {
                input_connections_.push_back(input);
            }
        }

        process_input();

    }

    void process_input()
    {
        for (const std::string& connection : input_connections_)
        {
            auto it {0};
            auto end {0};
            int key {};
            std::unordered_set<int> values {};

            while (end < connection.size() && connection[end] != '-')
            {
                ++end;
            }

            key = std::stoi(connection.substr(it, end - it));

            end++;
            it = end;

            while (end < connection.size())
            {
                if (connection[end] == ',')
                {
                    values.insert(std::stoi(connection.substr(it, end - it)));
                    it = end + 1;
                }

                ++end;
            }

            values.insert(std::stoi(connection.substr(it, end - it)));

            // To not overwrite existing connections
            if (graph_.find(key) != graph_.end())
            {
                graph_[key].insert(values.begin(), values.end());
            }
            else
            {
                graph_[key] = values;
            }

            // bi-directional graph
            for (int value : values)
            {
                if (graph_.find(value) == graph_.end())
                {
                    graph_[value] = {key};
                }
                graph_[value].insert(key);
            }
        }

    }


    int find_middle()
    {
        const int node_count = static_cast<int>(graph_.size());
        int side = 0;
        while (side * side < node_count)
        {
            ++side;
        }

        if (side * side != node_count)
        {
            throw std::runtime_error("Graph is not a square");
        }

        int middle = -1;
        int smallest_eccentricity = std::numeric_limits<int>::max();

        for (const auto& [source, unused] : graph_)
        {
            std::unordered_map<int, int> distance;
            std::queue<int> queue;

            distance[source] = 0;
            queue.push(source);

            while (!queue.empty())
            {
                const int current = queue.front();
                queue.pop();

                for (const int neighbor : graph_.at(current))
                {
                    if (distance.find(neighbor) ==
                        distance.end())
                    {
                        distance[neighbor] =
                            distance[current] + 1;

                        queue.push(neighbor);
                    }
                }
            }

            if (distance.size() != graph_.size())
            {
                throw std::runtime_error(
                    "Graph is disconnected"
                );
            }

            int eccentricity = 0;

            for (const auto& [node, node_distance] : distance)
            {
                eccentricity =
                    std::max(eccentricity, node_distance);
            }

            if (eccentricity < smallest_eccentricity ||
                (eccentricity == smallest_eccentricity && source < middle))
            {
                smallest_eccentricity = eccentricity;
                middle = source;
            }
        }

        return middle;
    }

    void solve()
    {
        int mid = find_middle();

        printGraph();
        std::cout << "Mid: " << mid << std::endl;
    }

    void printGraph()
    {
        for (const auto& [key, values] : graph_)
        {
            std::cout << key << ": ";
            for (const int value : values)
            {
                std::cout << value << " ";
            }
            std::cout << std::endl;
        }
    }

private:
    std::vector<std::string> input_connections_ {};
    std::unordered_map<int, std::unordered_set<int>> graph_ {};
    
};


int main() 
{
    LightSystem lightSystem;

    lightSystem.solve();

    return 0;
}
