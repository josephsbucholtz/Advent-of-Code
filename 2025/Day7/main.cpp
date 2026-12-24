#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <set>


class Manifold
{
public:
    std::set<std::pair<size_t, size_t>> splits {};

public:
    Manifold()
    {
        std::string line {};
        std::ifstream file("input.txt");
        // std::ifstream file("sample.txt");
        while (std::getline(file, line))
        {
            manifold_.push_back(line);
        }


        ROWS = manifold_.size();
        COLS = manifold_.at(0).size();

    }


// ------------ PART ONE ------------
    void dfs(size_t row, size_t col)
    {
        if (row < 0 || col < 0 || row >= ROWS || col >= COLS || splits.find({row, col}) != splits.end())
        {
            return;
        }

        // std::cout << "Visiting row " << row << ", col " << col << "\n";
        if (manifold_[row][col] == '.')
        {
            dfs(row + 1, col);
        }
        else if (manifold_[row][col] == '^')
        {
            splits.insert({row, col});
            dfs(row + 1, col - 1);
            dfs(row + 1, col + 1);
        }

    }

    void solve()
    {
        for (size_t col {}; col < COLS; ++col)
        {
            if (manifold_.at(0)[col] == 'S')
            {
                std::cout << "Starting DFS at column " << col << "\n";
                dfs(1, col);
                break;
            }
        }


    }


// ------------ HELPER FUNCTIONS ------------

    void printManifold()
    {
        for (const auto& line : manifold_)
        {
            std::cout << line << "\n";
        }
    }

private:
    std::vector<std::string> manifold_ {};
    size_t ROWS {};
    size_t COLS {};

};


int main()
{
    Manifold manifold;

    // manifold.printManifold();

    manifold.solve();

    std::cout << "Splits: " << manifold.splits.size() << "\n";

    return 0;
}