#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <unordered_set>



class MotherBoard
{
public:
    MotherBoard()
    {
        // READ INPUT FROM FILE
        std::string line {};
        std::ifstream file("sample.txt");
        // std::ifstream file("test.txt");
        // std::ifstream file("input.txt");
        if (file.is_open())
        {
            while (std::getline(file, line))
            {
                m_board.push_back(line);
            }
        }

        ROWS = m_board.size();
        COLS = m_board.at(0).size();

        // PRINT BOARD
        // printBoard();
    }

    bool deduced_trace(int row, int col)
    {
        std::unordered_set<char> domain {'|', '-', 'F', '7', 'L', 'J'};

        // DIRECTIONS: up, down, left, right
        std::vector<std::vector<int>> DIRECTIONS {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};


        // PRUNE DOMAINS BASED ON NEIGHBORS
        for (const auto& dir : DIRECTIONS)
        {
            char neighbor {};
            if (row + dir[0] < 0 || row + dir[0] >= ROWS || col + dir[1] < 0 || col + dir[1] >= COLS)
            {
                neighbor = '#';
            } 
            else
            {
                neighbor = m_board[row + dir[0]][col + dir[1]];
            }

            if (dir[0] == -1 && dir[1] == 0) // up
            {
                if (neighbor == '|' || neighbor == 'F' || neighbor == '7')
                {
                    domain.erase('-');
                    domain.erase('F');
                    domain.erase('7');
                } 
                else if (neighbor == '-' || neighbor == 'L' || neighbor == 'J' || neighbor == '#')
                {
                    domain.erase('|');
                    domain.erase('L');
                    domain.erase('J');
                }
            }

            if (dir[0] == 1 && dir[1] == 0) // down
            {
                if (neighbor == '|' || neighbor == 'L' || neighbor == 'J')
                {
                    domain.erase('-');
                    domain.erase('L');
                    domain.erase('J');
                } 
                else if (neighbor == '-' || neighbor == 'F' || neighbor == '7' || neighbor == '#')
                {
                    domain.erase('|');
                    domain.erase('F');
                    domain.erase('7');
                }
            }

            if (dir[0] == 0 && dir[1] == -1) // left
            {
                if (neighbor == '-' || neighbor == 'F' || neighbor == 'L')
                {
                    domain.erase('|');
                    domain.erase('F');
                    domain.erase('L');
                }
                else if (neighbor == '|' || neighbor == '7' || neighbor == 'J' || neighbor == '#')
                {
                    domain.erase('-');
                    domain.erase('7');
                    domain.erase('J');
                }
            }

            if (dir[0] == 0 && dir[1] == 1) // right
            {
                if (neighbor == '-' || neighbor == '7' || neighbor == 'J')
                {
                    domain.erase('|');
                    domain.erase('7');
                    domain.erase('J');

                }
                else if (neighbor == '|' || neighbor == 'F' || neighbor == 'L' || neighbor == '#')
                {
                    domain.erase('-');
                    domain.erase('F');
                    domain.erase('L');
                }
            }
        }


        if (domain.size() == 1)
        {
            m_board[row][col] = *domain.begin();
            return true;
        }

        return false;
    }

    void solveBoard()
    {

        bool changed { true };
        while (changed)
        {
            changed = false;

            for (size_t i {}; i < ROWS; ++i)
            {
                for (size_t j {}; j < COLS; ++j)
                {
                    if (m_board[i][j] == '.')
                    {
                        if (deduced_trace(i, j))
                        {
                            changed = true;
                        }
                    }
                }
            }
        }
    }

    void solveCost()
    {
        for (size_t i {}; i < ROWS; ++i)
        {
            for (size_t j {}; j < COLS; ++j)
            {
                if (m_board[i][j] == '.' || m_board[i][j] == '#')
                {
                    continue;
                }

                total_cost += calculateTileCost(i, j);
            }
        }

    }

    long long calculateTileCost(size_t row, size_t col)
    {
        /*
        tile_cost = base * position factor 
        position factor = 1 + row + 1000 * col
        */
        const char tile = m_board[row][col];
        const long long base { m_base_cost.at(tile) };
        
        return base * (1 + static_cast<long long>(row) + 1000 * static_cast<long long>(col));
    }

    void printBoard()
    {
        for (const auto& row : m_board)
        {
            std::cout << row << std::endl;
        }
    }

    long long getTotalCost() const
    {
        return total_cost;
    }

private:
    std::vector<std::string> m_board {};
    long long total_cost {};
    size_t ROWS {};
    size_t COLS {};
    std::unordered_map<char, long long> m_base_cost {
        {'|', 2},
        {'-', 3},
        {'F', 5},
        {'7', 7},
        {'L', 11},
        {'J', 13}
    };
};

int main() 
{
    MotherBoard mb;

    mb.solveBoard();
    mb.solveCost();
    mb.printBoard();
    std::cout << "Total Cost: " << mb.getTotalCost() << std::endl;
    return 0;

}