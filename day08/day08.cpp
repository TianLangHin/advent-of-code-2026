#include <iostream>
#include <ranges>
#include <sstream>
#include <string>
#include <vector>

std::string part1(std::string& seed, int start, int length) {
    std::vector<char> chars = seed | std::ranges::to<std::vector>();

    std::size_t target_length = start + length - 1;

    int step = 1;
    while (chars.size() < target_length) {
        for (int i = 2 * step - 2; i >= step - 1; --i) {
            chars.push_back(chars[i]);
        }
        ++step;
    }

    std::string ans(chars.begin(), chars.end());

    return ans.substr(start - 1, length);
}

int main() {
    std::string token;

    std::string seed;
    int start;
    int length;

    std::cin >> token;
    std::cin >> seed;

    std::cin >> token;
    std::cin >> token;
    std::cin >> start;

    std::cin >> token;
    std::cin >> token;
    std::cin >> length;

    std::cout << part1(seed, start, length) << '\n';

    return 0;
}
