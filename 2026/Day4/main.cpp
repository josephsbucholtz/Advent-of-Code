#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <climits>


class Printer
{
public:
    Printer()
    {
        // Read input file
        std::string input {};
        std::ifstream file("test.txt");
        // std::ifstream file("input.txt");
        if (file.is_open())
        {
            while (std::getline(file, input))
            {
                barcodes_.push_back(input);
            }
        }
        file.close();

    }

    bool fits(std::string& instruction, size_t length, const std::string& barcode) const
    {
        if (length == 0 || domain_.empty())
            return false;

        std::vector<char> assigned(length, '\0');

        for (std::size_t i = 0; i < barcode.size(); ++i)
        {
            if (barcode[i] == '?')
                continue;

            std::size_t slot = i % length;

            if (assigned[slot] != '\0' &&
                assigned[slot] != barcode[i])
            {
                return false;
            }

            assigned[slot] = barcode[i];
        }

        // Choose any domain character for unconstrained slots.
        instruction.resize(length);

        for (std::size_t i = 0; i < length; ++i)
        {
            instruction[i] =
                assigned[i] != '\0' ? assigned[i] : domain_[0];
        }

        return true;
    }

    void solve()
    {
        for (const auto& barcode : barcodes_)
        {
            std::string instruction {};

            for (size_t i {1}; i <= barcode.length(); ++i)
            {
                if (fits(instruction, i, barcode))
                {
                    break;
                }
            }

            total_instructions_ += static_cast<int>(instruction.size());

        }
    }

    int getRequiredInstructions() const
    {
        return total_instructions_;
    }

private:
    std::vector<std::string> barcodes_ {};
    std::vector<char> domain_ {'r', 'o', 'y', 'g', 'b', 'v'};
    int total_instructions_ {};
};

int main() 
{
    Printer printer;

    printer.solve();

    std::cout << printer.getRequiredInstructions() << std::endl;

    return 0;
}