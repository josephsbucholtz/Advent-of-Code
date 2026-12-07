#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <unordered_map>
#include <unordered_set>
#include <cmath>

class LightSystem
{
public:
    LightSystem()
    {
        // READ INPUT FROM FILE
        std::string input {};
        std::ifstream file("test.txt");
        // std::ifstream file("input.txt");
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

    void solve()
    {
        square_length_ = std::sqrt(graph_.size());

        int mid = std::ceil(square_length_ / 2.0);


        std::cout << "Mid: " << mid << std::endl;
    }

    void printGraph()
    {
        for (const auto& [key, values] : graph_)
        {
            std::cout << key << ": ";
            for (int value : values)
            {
                std::cout << value << " ";
            }
            std::cout << std::endl;
        }
    }

private:
    std::vector<std::string> input_connections_ {};
    std::unordered_map<int, std::unordered_set<int>> graph_ {};
    int square_length_ {};
    
};


int main() 
{
    LightSystem lightSystem;

    lightSystem.solve();

    return 0;
}