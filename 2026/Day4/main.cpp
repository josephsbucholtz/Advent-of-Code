#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>


int main() 
{
    // Read input file
    std::vector<std::string> barcodes {};
    std::string input {};
    std::ifstream file("test.txt");
    // std::ifstream file("input.txt");
    if (file.is_open())
    {
        while (std::getline(file, input))
        {
            barcodes.push_back(input);
        }
    }
    file.close();
    

    

    return 0;
}