#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <set>


struct Region
{
    std::vector<std::vector<char>> cells {};
    int ROWS {};
    int COLS {};
    long min_instructions {};

    long dfs(int i, int j, long steps, std::vector<std::vector<bool>>& visited)
    {
        if (i < 0 || i >= ROWS || j < 0 || j >= COLS || cells[i][j] == '#' || visited[i][j]) 
        {
            return 0;
        }

        if (cells[i][j] == 'S')
            return steps;

        visited[i][j] = true;

        long min_steps = LONG_MAX;

        const std::vector<std::pair<int, int>> directions = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

        for (const auto& [di, dj] : directions)
        {
            long result = dfs(
                i + di,
                j + dj,
                steps + 1,
                visited
            );

            if (result > 0)
                min_steps = std::min(min_steps, result);
        }

        visited[i][j] = false;

        return min_steps == LONG_MAX ? 0 : min_steps;
    }

    void calculateMinInstructions()
    {
        
        for (size_t i {}; i < ROWS; ++i)
        {
            for (size_t j {}; j < COLS; ++j)
            {
                if (cells[i][j] == '@')
                {
                    std::vector<std::vector<bool>> visited( ROWS, std::vector<bool>(COLS, false));
                    min_instructions += dfs(i, j, 0, visited);
                }
            }
        }

    }

    void printRegion()
    {
        for (size_t i {}; i < ROWS; ++i)
        {
            for (size_t j {}; j < COLS; ++j)
            {
                std::cout << cells[i][j];
            }
            std::cout << std::endl;
        }
        std::cout << ROWS << "x" << COLS << std::endl;
        std::cout << "Min instructions: " << min_instructions << std::endl;
    }
};


class Lake
{
public:
    Lake()
    {
        // READ INPUT FROM FILE
        std::string line {};
        // std::ifstream file("sample.txt");
        std::ifstream file("input.txt");

        Region current_region {};
        auto addRegion = [&]()
        {
            if (current_region.cells.empty())
                return;

            current_region.ROWS =
                static_cast<int>(current_region.cells.size());

            current_region.COLS =
                static_cast<int>(current_region.cells[0].size());

            lake_.push_back(current_region);
            current_region = Region{};
        };

        while (std::getline(file, line))
        {
            if (line.empty())
            {
                addRegion();
                continue;
            }

            current_region.cells.emplace_back(
                line.begin(),
                line.end()
            );
        }

        addRegion();
    }


    void solve()
    {
        for (Region& region : lake_)
        {
            region.calculateMinInstructions();
        }
    }

    long long instruction_product() const 
    {
        long long product = 1;
        for (const Region& region : lake_)
        {
            product *= region.min_instructions;
        }
        return product;
    }

    void printLake()
    {
        for (Region& region : lake_)
        {
            region.printRegion();
            std::cout << std::endl;
        }
    }

private:
    std::vector<Region> lake_ {};

};

int main() 
{
    Lake lake {};

    lake.solve();

    lake.printLake();
    std::cout << "Instruction product: " << lake.instruction_product() << std::endl;

    return 0;
}