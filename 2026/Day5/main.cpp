#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <unordered_set>
#include <sstream>

class FancyMicrowave
{
public:
    FancyMicrowave() 
    {
        // Read input file
        std::string input {};
        // std::ifstream file("test.txt");
        std::ifstream file("input.txt");
        if (file.is_open())
        {
            while (std::getline(file, input))
            {
                buttons_.push_back(input);
            }
        }
        file.close();

    }

    std::pair<int, bool> calculate_function(const std::vector<std::string>& subset) const
    {
        int answer { 0 };
        bool overflow { false };
        
        for (const auto& button : subset)
        {
            if (button[2] == ']')
            {
                if (answer == 0)
                {
                    answer = std::stoi(button.substr(1, 1));
                    continue;
                }
                
                int a = answer;
                a = answer * 10 + std::stoi(button.substr(1, 1));
                if (a > 9999)
                {
                    overflow = true;
                    break;
                }
                answer = a;

            }
            else if (button[1] == '*')
            {
                auto i {0};
                while (button[i] != ']')
                {
                    i++;
                }

                int b = std::stoi(button.substr(2, 2));
                int a = answer;

                if (a * b > 9999)
                {
                    overflow = true;
                    break;
                }

                answer *= b;
            }
            
            else if (button[1] == '/')
            {
                auto i {0};
                while (button[i] != ']')
                {
                    i++;
                }

                int d = std::stoi(button.substr(2, 2));
                answer /= d;
            }

            else if (button[1] == 'o')
            {
                std::ostringstream stream;
                stream << std::oct << answer;

                std::string octal = stream.str();
                int result = std::stoi(octal);
                if (result > 9999)
                {
                    overflow = true;
                    break;
                }
                answer = result;
            }

            else if (button[1] == 'b')
            {
                if (answer <= 9)
                {
                    answer = 0;
                } 
                else 
                {
                    answer /= 10;
                }
                
            }
            else {
                char og = button[1];
                char change = button[4];

                std::string answer_str = std::to_string(answer);

                std::replace(answer_str.begin(), answer_str.end(), og, change);

                if (answer_str.size() > 4)
                {
                    overflow = true;
                    break;
                }

                answer = std::stoi(answer_str);
            }
        }

        return { answer, overflow};
    }

    void dfs(std::vector<std::string>& subset)
    {
        std::pair<int, bool> result { 0, false };
        if (!subset.empty())
        {
            result = calculate_function(subset);

            if (!result.second) distinct_values_.insert(result.first);
        }
        
        if (result.second || subset.size() >= 8)
            return;

        for (const auto& button : buttons_)
        {
            subset.push_back(button);
            dfs(subset);
            subset.pop_back();
        }
    }


    void solve() 
    {
        std::vector<std::string> subset {};
        dfs(subset);

        for (const auto& value : distinct_values_)
        {
            total_sum_ += value;
        }
    }


    int getTotalSum() const
    {
        return total_sum_;
    }

private:
    std::unordered_set<int> distinct_values_ {};
    std::vector<std::string> buttons_ {};
    int total_sum_ {};

};


int main()
{
    FancyMicrowave microwave;

    microwave.solve();

    std::cout << "Total sum: " << microwave.getTotalSum() << std::endl;

    return 0;
}