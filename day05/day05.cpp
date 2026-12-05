#include <iostream>
#include <numeric>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

enum class ButtonType {
    Append,
    Multiply,
    Divide,
    Replace,
    Octal,
    Backspace
};

struct Button {
    ButtonType bt;
    int v1;
    int v2;
};

int apply(Button& button, int num) {
    if (button.bt == ButtonType::Append) {
        return num * 10 + button.v1;
    } else if (button.bt == ButtonType::Multiply) {
        return num * button.v1;
    } else if (button.bt == ButtonType::Divide) {
        return num / button.v1;
    } else if (button.bt == ButtonType::Replace) {
        std::string str_num = std::to_string(num);
        char c1 = static_cast<char>(button.v1 + 48);
        char c2 = static_cast<char>(button.v2 + 48);
        std::replace(str_num.begin(), str_num.end(), c1, c2);
        return std::stoi(str_num);
    } else if (button.bt == ButtonType::Octal) {
        int oct = 0;
        int shift = 1;
        while (num != 0) {
            oct += (num & 7) * shift;
            num = num >> 3;
            shift *= 10;
        }
        return oct;
    } else if (button.bt == ButtonType::Backspace) {
        return num / 10;
    }
    std::unreachable();
}

int part1(std::vector<Button>& buttons) {
    std::unordered_set<int> total_nums {0};
    std::unordered_set<int> nums {0};
    for (int i = 0; i < 3; ++i) {
        std::unordered_set<int> new_nums {};
        for (int num : nums) {
            for (auto& button : buttons) {
                int new_num = apply(button, num);
                new_nums.insert(new_num);
            }
        }
        nums = new_nums;
        total_nums.insert(nums.begin(), nums.end());
    }
    return std::reduce(total_nums.begin(), total_nums.end());
}

int part2(std::vector<Button>& buttons) {
    std::unordered_set<int> nums {0};
    std::vector<int> stack {0};
    while (!stack.empty()) {
        int n = stack.back();
        stack.pop_back();

        for (Button& button : buttons) {
            int new_n = apply(button, n);
            if (!nums.contains(new_n) && new_n < 10000) {
                nums.insert(new_n);
                stack.push_back(new_n);
            }
        }
    }
    return std::reduce(nums.begin(), nums.end());
}

int main() {
    std::vector<Button> buttons {};
    std::string s;
    while (std::cin >> s) {
        if (s == "[oct]") {
            buttons.push_back(Button { ButtonType::Octal, 0, 0 });
        } else if (s == "[bksp]") {
            buttons.push_back(Button { ButtonType::Backspace, 0, 0 });
        } else if (s.size() == 3) {
            int num = static_cast<int>(s[1] - '0');
            buttons.push_back(Button { ButtonType::Append, num, 0 });
        } else if (s[1] == '*') {
            int num = static_cast<int>(s[2] - '0');
            buttons.push_back(Button { ButtonType::Multiply, num, 0 });
        } else if (s[1] == '/') {
            int num = static_cast<int>(s[2] - '0');
            buttons.push_back(Button { ButtonType::Divide, num, 0 });
        } else {
            int n1 = static_cast<int>(s[1] - '0');
            int n2 = static_cast<int>(s[4] - '0');
            buttons.push_back(Button { ButtonType::Replace, n1, n2 });
        }
    }

    std::cout << part1(buttons) << '\n';
    std::cout << part2(buttons) << '\n';

    return 0;
}
