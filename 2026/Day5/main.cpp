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

// ------------ PART ONE ---------------

    int calculate_function(const std::vector<std::string>& subset) const
    {
        int answer { 0 };
        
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

                answer = std::stoi(answer_str);
            }
        }

        return answer;
    }

    void dfs(std::vector<std::string>& subset)
    {
        int result {};
        if (!subset.empty())
        {
            result = calculate_function(subset);
            distinct_values_.insert(result);
        }
        
        if (subset.size() >= 3)
            return;

        for (const auto& button : buttons_)
        {
            subset.push_back(button);
            dfs(subset);
            subset.pop_back();
        }
    }


    // ------------- PART TWO ----------------------

    void solve2()
    {
        dfs2(0);

        for (const auto& value : distinct_values_)
        {
            total_sum_ += value;
        }
    }

    void dfs2(int value)
    {
        if (!seen_.insert(value).second)
            return; 

        distinct_values_.insert(value);

        for (const auto& button : buttons_)
        {
            int next = apply_button(value, button);
            dfs2(next);
        }
    }

    int apply_button(int answer, const std::string& button)
    {
        if (button[2] == ']')
        {
            long long result =
                static_cast<long long>(answer) * 10 +
                std::stoi(button.substr(1, 1));

            return result <= 9999 ? static_cast<int>(result) : answer;
        }
        else if (button[1] == '*')
        {
            int multiplier = std::stoi(button.substr(2));

            long long result =
                static_cast<long long>(answer) * multiplier;

            return result <= 9999 ? static_cast<int>(result) : answer;
        }
        else if (button[1] == '/')
        {
            int divisor = std::stoi(button.substr(2));
            return answer / divisor;
        }
        else if (button[1] == 'o')
        {
            std::ostringstream stream;
            stream << std::oct << answer;

            long long result = std::stoll(stream.str());

            return result <= 9999 ? static_cast<int>(result) : answer;
        }
        else if (button[1] == 'b')
        {
            return answer / 10;
        }
        else 
        {
            char original = button[1];
            char replacement = button[4];

            std::string candidate = std::to_string(answer);

            std::replace( candidate.begin(), candidate.end(), original, replacement);

            if (candidate.size() <= 4)
                return std::stoi(candidate);

            return answer; 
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
    std::unordered_set<int> seen_ {};
    long long total_sum_ {};

};


int main()
{
    FancyMicrowave microwave;

    // microwave.solve();
    microwave.solve2();

    // std::cout << "Total sum: " << microwave.getTotalSum() << std::endl;
    std::cout << "Total sum: " << microwave.getTotalSum() << std::endl;

    return 0;
}