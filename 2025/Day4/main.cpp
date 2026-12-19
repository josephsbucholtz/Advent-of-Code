#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <set>

class Day4
{
public:
    long accessible_count { 0 };

public:

    Day4()
    {
        std::string line {};
        std::ifstream file("input.txt");
        // std::ifstream file("sample.txt");
        while (std::getline(file, line))
        {
            std::vector<char> chars;
            for (auto& c : line)
            {
                chars.push_back(c);
            }

            grid_.push_back(chars);
        }

        ROWS = grid_.size();
        COLS = grid_.at(0).size();

    }

    bool is_accessible(size_t i, size_t j) const
    {
        int count {};
        int row { static_cast<int>(i) };
        int col { static_cast<int>(j) };

        for (const auto& [dr, dc] : DIRECTIONS)
        {
            int nr { row + dr };
            int nc { col + dc };

            if (nr < 0 || nr >= static_cast<int>(ROWS) || nc < 0 || nc >= static_cast<int>(COLS))
            {
                continue;
            }

            if (grid_[nr][nc] == '@')
            {
                ++count;
            }
        }

        return count < 4;
    }

    void solve()
    {
        bool still_accessible { true };
        
        while (still_accessible)
        {
            still_accessible = false;

            for (size_t i {}; i < ROWS; ++i)
            {
                for (size_t j {}; j < COLS; ++j)
                {
                    if (grid_[i][j] == '@') 
                    {
                        if (is_accessible(i , j))
                        {
                            ++accessible_count;
                            still_accessible = true;
                            accessible_cells_.insert({i, j});
                        }
                    }
                }
            }


            for (const auto& [i, j] : accessible_cells_)
            {
                grid_[i][j] = '.';
            }
            accessible_cells_.clear();

        }
    }

private:
    std::vector<std::vector<char>> grid_;
    size_t ROWS {};
    size_t COLS {};
    std::vector<std::pair<int, int>> DIRECTIONS {
        {-1, -1}, {-1, 0}, {-1, 1},
        {0, -1}, {0, 1},
        {1, -1}, {1, 0}, {1, 1}
    };
    std::set<std::pair<size_t, size_t>> accessible_cells_;
};


int main()
{
    Day4 day4;

    day4.solve();

    std::cout << "Accessible count: " << day4.accessible_count << std::endl;
    return 0;
}