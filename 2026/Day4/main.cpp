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

    bool check_instruction(const std::string& instruction, const std::string& barcode) const
    {
        if (instruction.empty())
        {
            return false;
        }

        auto it = 0;
        for (size_t i {}; i < barcode.length(); ++i)
        {
            if (barcode[i] == '?')
            {
                it = (it + 1) % instruction.length();
                continue;
            }

            if (instruction[it] != barcode[i])
            {
                return false;
            }

            it = (it + 1) % instruction.length();
        }

        return true;
    }


    bool dfs(int index, const std::string& barcode, std::string& instruction) 
    {
        if (index >= barcode.length())
        {
            return true;
        }
        if (check_instruction(instruction, barcode))
        {
            return true;
        }

        if (barcode[index] == '?')
        {
            for (char c : domain_)
            {
                instruction.push_back(c);
                return dfs(index + 1, barcode, instruction);
            }
        }
        
        instruction.push_back(barcode[index]);
        return dfs(index + 1, barcode, instruction);
    }

    void solve()
    {
        for (const auto& barcode : barcodes_)
        {

            std::string instruction {};
            int result {INT_MAX};
            if (dfs(0, barcode, instruction))
            {
                result = std::min(result, static_cast<int>(instruction.length()));
            }

            std::cout << "Result: " << result << std::endl;
            total_instructions_ += result;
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