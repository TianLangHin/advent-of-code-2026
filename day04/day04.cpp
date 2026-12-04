#include <algorithm>
#include <functional>
#include <iostream>
#include <ranges>
#include <string>
#include <unordered_map>
#include <vector>

int solve(std::string& barcode) {
    std::unordered_map<char, std::vector<int>> freq {};
    int length = barcode.size();
    for (int i = 0; i < length; ++i) {
        if (barcode[i] != '?') {
            freq[barcode[i]].push_back(i);
        }
    }
    if (freq.size() == 0) {
        return 1;
    }
    for (int base = 1; base < length; ++base) {
        std::vector<bool> used_positions(base, false);
        bool clash = false;
        for (auto& [c, positions] : freq) {
            std::vector<bool> current_positions(base, false);
            for (int pos : positions) {
                if (used_positions[pos % base]) {
                    clash = true;
                } else {
                    current_positions[pos % base] = true;
                }
            }
            if (clash) {
                break;
            }
            for (int i = 0; i < base; ++i) {
                used_positions[i] = used_positions[i] || current_positions[i];
            }
        }
        if (!clash) {
            return base;
        }
    }
    return length;
}

int main() {
    std::vector<std::string> barcodes {};
    std::string s;
    while (std::cin >> s) {
        barcodes.push_back(s);
    }

    std::cout << std::ranges::fold_left(barcodes | std::views::transform(solve), 0, std::plus<int> {}) << '\n';

    std::string new_s {};
    for (auto& barcode : barcodes) {
        new_s += barcode;
    }

    std::cout << solve(new_s) << '\n';

    return 0;
}
