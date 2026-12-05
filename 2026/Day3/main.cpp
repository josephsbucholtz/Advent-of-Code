#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>
#include <algorithm>
#include <vector>

using Point = std::pair<int, int>;

class Foggy_Forrest
{
public:
    Foggy_Forrest()
    {
        // Read input from file
        std::string line{};
        // std::ifstream file("test1.txt");
        // std::ifstream file("test2.txt");
        // std::ifstream file("test3.txt");
        // std::ifstream file("test4.txt");
        std::ifstream file("input.txt");
        if (file.is_open())
        {
            while (std::getline(file, line))
            {
                matrix_.push_back(line);
            }
        }
        file.close();

        ROWS_ = matrix_.size();
        COLS_ = matrix_[0].length();
    }

// --------- PART ONE ---------
    bool is_square(size_t top_left_row, size_t top_left_col, size_t top_right_col)
    {
        Point bottom_left{ top_left_row + (top_right_col - top_left_col), top_left_col };
        Point bottom_right{ top_left_row + (top_right_col - top_left_col), top_right_col };

        if (bottom_left.first >= ROWS_ || bottom_right.first >= ROWS_)
        {
            return false;
        }

        if ( matrix_[bottom_left.first][bottom_left.second] == '#' &&
            matrix_[bottom_right.first][bottom_right.second] == '#')
        {
            return true;
        }

        return false;
    }

    int check_inline_squares(size_t row, size_t col)
    {
        int result{};

        for (size_t top_right_col{col+1}; top_right_col < COLS_; top_right_col++)
        {
            if (matrix_[row][top_right_col] == '#')
            {
                if (is_square(row, col, top_right_col))
                {
                    ++result;
                }
            }
        }

        return result;
    }


// --------- PART TWO ---------
    bool is_rotated_square(size_t top_row, size_t top_col, size_t right_row, size_t right_col)
    {
        int dx = right_row - top_row;
        int dy = right_col - top_col;
        Point other_point1 {top_row + dy, top_col - dx };
        Point other_point2 { right_row + dy, right_col - dx };


        if (other_point1.first >= ROWS_ || other_point1.first < 0 ||
            other_point1.second >= COLS_ || other_point1.second < 0 ||
            other_point2.first >= ROWS_ || other_point2.first < 0 ||
            other_point2.second >= COLS_  || other_point2.second < 0)
        {
            return false;
        }

        return matrix_[other_point1.first][other_point1.second] == '#' &&
            matrix_[other_point2.first][other_point2.second] == '#';
    }    


    int check_rotated_squares(size_t row, size_t col)
    {
        int result{};

        for (size_t right_row{row+1}; right_row < ROWS_; right_row++)
        {
            for (size_t right_col{col+1}; right_col < COLS_; right_col++)
            {
                if (matrix_[right_row][right_col] == '#')
                {
                    if (is_rotated_square(row, col, right_row, right_col))
                    {
                        ++result;
                    }
                }
            }
        }

        return result;
    }

    int solve()
    {
        int result {};

        for (size_t row{}; row < ROWS_; ++row)
        {
            for (size_t col{}; col < COLS_; ++col)
            {
                if (matrix_[row][col] == '#')
                {
                    //PART ONE
                    result += check_inline_squares(row, col);

                    //PART TWO 
                    result += check_rotated_squares(row, col);
                }
            }
        }

        return result;
    }


private:
    std::vector<std::string> matrix_{};
    size_t ROWS_{};
    size_t COLS_{};
};

int main()
{
    Foggy_Forrest foggy_forest{};

    int result = foggy_forest.solve();
    std::cout << result << std::endl;

    return 0;
}