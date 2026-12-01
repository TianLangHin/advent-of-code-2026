#include <functional>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <utility>

using Pair = std::pair<int, int>;

template <typename T>
int solve(std::unordered_map<int, int>& ids) {
    std::priority_queue<Pair, std::vector<Pair>, T> pq {};
    for (auto& [key, value] : ids) {
        pq.push({ value, key });
        if (pq.size() > 3) {
            pq.pop();
        }
    }

    int product = 1;
    while (!pq.empty()) {
        product *= pq.top().second;
        pq.pop();
    }
    return product;
}

int part1(std::unordered_map<int, int>& ids) {
    return solve<std::greater<Pair>>(ids);
}

int part2(std::unordered_map<int, int>& ids) {
    return solve<std::less<Pair>>(ids);
}

int main() {
    std::unordered_map<int, int> ids {};
    int x;
    while (std::cin >> x) {
        ids[x]++;
    }

    std::cout << part1(ids) << '\n';
    std::cout << part2(ids) << '\n';
}
