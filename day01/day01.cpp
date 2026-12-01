#include <functional>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <utility>
#include <vector>

int part1(std::vector<int>& v) {
    std::unordered_map<int, int> ids {};
    for (int x : v) {
        ids[x]++;
    }

    using Pair = std::pair<int, int>;
    std::priority_queue<Pair, std::vector<Pair>, std::greater<Pair>> pq {};
    for (auto [key, value] : ids) {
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

int part2(std::vector<int>& v) {
    std::unordered_map<int, int> ids {};
    for (int x : v) {
        ids[x]++;
    }

    using Pair = std::pair<int, int>;
    std::priority_queue<Pair, std::vector<Pair>> pq {};
    for (auto [key, value] : ids) {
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

int main() {
    std::vector<int> ids {};

    int x;
    while (std::cin >> x) {
        ids.push_back(x);
    }

    std::cout << part1(ids) << '\n';
    std::cout << part2(ids) << '\n';
}
