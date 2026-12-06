#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <fstream>


class LightSystem
{
public:
    LightSystem()
    {
        // READ INPUT FROM FILE
        std::string input {};
        std::ifstream file("test.txt");
        // std::ifstream file("input.txt");
        if (file.is_open())
        {
            while (std::getline(file, input))
            {
                input_connections_.push_back(input);
            }
        }
        
    }



    void solve()
    {
    }


private:
    std::vector<std::string> input_connections_;
    
};


int main() 
{
    LightSystem lightSystem;

    lightSystem.solve();

    return 0;
}