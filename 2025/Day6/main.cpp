#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>


class Compactor
{
public:
    long long grand_total {};

public:
    Compactor()
    {
        std::string line {};
        std::ifstream file("input.txt");
        // std::ifstream file("sample.txt");
        while (std::getline(file, line))
        {
            std::istringstream iss(line);
            if (line.at(0) != '*' && line.at(0) != '+')
            {
                std::vector<long> expression {};
                long value {};
                while (iss >> value)
                {
                    expression.push_back(value);
                }
                expressions_.push_back(expression);
            }
            else
            {
                char op {};
                while (iss >> op)
                {
                    operators_.push_back(op);

                }

                operators_.push_back(op);
            }
        }

        ROWS = expressions_.size();
        COLS = expressions_.at(0).size();

    }


    void solveP1()
    {
        for (size_t col {}; col < COLS; ++col)
        {
            long long total { };

            for (size_t row {}; row < ROWS; ++row)
            {
                if (operators_[col] == '*')
                {
                    if (total == 0) total = 1;

                    total *= expressions_[row][col];
                } 
                else if (operators_[col] == '+')
                {
                    total += expressions_[row][col];
                }

                else
                {
                    std::cerr << "Unknown operator: " << operators_[col] << "\n";
                }
            }

            grand_total += total;
        }
    }


    void printExpressions()
    {
        for (const auto& expression : expressions_)
        {
            for (long value : expression)
            {
                std::cout << value << " ";
            }
            std::cout << "\n";
        }
    }

    void printOperators()
    {
        for (char op : operators_)
        {
            std::cout << op << " ";
        }
        std::cout << "\n";
    }

private:
    std::vector<std::vector<long>> expressions_ {};
    std::vector<char> operators_ {};
    size_t ROWS {};
    size_t COLS {};

};


int main()
{
    Compactor compactor;


    compactor.solveP1();

    // compactor.printExpressions();
    // compactor.printOperators();

    std::cout << "Grand total: " << compactor.grand_total << "\n";

    return 0;
}