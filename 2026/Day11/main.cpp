#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>


class Machine
{
public:
    Machine()
    {
        // READ INPUT FROM FILE
        std::string line {};
        // std::ifstream file("sample.txt");
        std::ifstream file("input.txt");

        while (std::getline(file, line))
        {
            std::istringstream iss(line);

            std::cout << line << std::endl;
            std::vector<std::string> tokens;
            std::string token;
            while (iss >> token)
            {
                tokens.push_back(token);
            }

            instructions_.push_back(tokens);
        }
    }   

    void evaluateInstruction(const std::vector<std::string>& instruction)
    {
        switch (instruction.size())
        {
            case 5:
            {
                if (instruction.at(3) == "+")
                {
                    accumulator_ = accumulator_ + std::stoll(instruction.at(4));
                }
                else 
                {
                    accumulator_ = std::stoll(instruction.at(2)) - accumulator_;
                }

                break;
            }

            case 9:
            {
                if (instruction.at(3) == "+" && instruction.at(7) == "<")
                {
                    long long b = std::stoll(instruction.at(8));
                    if (accumulator_ < b)
                    {
                        accumulator_ = accumulator_ + std::stoll(instruction.at(4));
                    }
                }
                else if (instruction.at(3) == "+" && instruction.at(7) == ">")
                {
                    long long b = std::stoll(instruction.at(8));
                    if (accumulator_ > b)
                    {
                        accumulator_ = accumulator_ + std::stoll(instruction.at(4));
                    }
                }
                else if (instruction.at(3) == "-" && instruction.at(7) == "<")
                {
                    long long b = std::stoll(instruction.at(8));
                    if (accumulator_ < b)
                    {
                        accumulator_ = std::stoll(instruction.at(2)) - accumulator_;
                    }
                }
                else if (instruction.at(3) == "-" && instruction.at(7) == ">")
                {
                    long long b = std::stoll(instruction.at(8));
                    if (accumulator_ > b)
                    {
                        accumulator_ = std::stoll(instruction.at(2)) - accumulator_;
                    }
                }

                break;
            }

            default:
            {
                std::cerr << "Unknown instruction size: " << instruction.size() << std::endl;
            }
        }
    }


    void solve()
    {
        for (const auto& instruction : instructions_)
        {
            evaluateInstruction(instruction);
        }
    }

    long long getAccumulator() const
    {
        return accumulator_;
    }   

private:
    std::vector<std::vector<std::string>> instructions_ {};
    long long accumulator_ { 2026 };

};


int main()
{
    Machine machine;
    machine.solve();
    std::cout << machine.getAccumulator() << std::endl;
    return 0;
}