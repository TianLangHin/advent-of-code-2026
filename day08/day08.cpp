#include <algorithm>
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

char get_char(std::string& seed, unsigned long long index, unsigned long long m) {
    if (index < m) {
        return seed[index];
    }
    auto range = std::views::iota(1ull, 20000000ull);
    unsigned long long j = *std::ranges::upper_bound(
        range.begin(),
        range.end(),
        index - m,
        {},
        [](unsigned long long n) { return n * (n - 1) / 2; }) - 1;

    unsigned long long k = index - m - j * (j - 1) / 2;
    unsigned long long new_index = 2 * j - 2 - k;

    return get_char(seed, new_index, m);
}

std::string part2(std::string& seed, int initial_start, int length) {
    unsigned long long start = 100'000'000'000'000ull - 1 + initial_start;

    std::string ans = "";
    for (auto index = start; index < start + length; ++index) {
        ans += get_char(seed, index, seed.size());
    }
    return ans;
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
    std::cout << part2(seed, start, length) << '\n';

    return 0;
}
