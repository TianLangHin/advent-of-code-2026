#include <iostream>
#include <queue>
#include <ranges>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

std::unordered_map<int, int> bfs(std::unordered_map<int, std::unordered_set<int>>& graph, int start) {
    std::unordered_map<int, int> dist {};
    std::queue<std::pair<int, int>> open {};
    open.push(std::pair { start, 0 });

    while (!open.empty()) {
        auto [node, count] = open.front();
        open.pop();

        if (dist.contains(node)) {
            continue;
        }
        dist[node] = count;

        for (auto v : graph[node]) {
            if (!dist.contains(v)) {
                open.push(std::pair { v, count + 1 });
            }
        }
    }

    return dist;
}

int part1(std::unordered_map<int, std::unordered_set<int>>& graph) {
    auto corners = graph
        | std::views::filter([](const auto& entry) { return entry.second.size() == 2; })
        | std::views::transform([](const auto& entry) { return entry.first; })
        | std::ranges::to<std::vector>();

    auto maps = corners
        | std::views::transform([&](const auto& corner) { return bfs(graph, corner); })
        | std::ranges::to<std::vector>();

    auto centre = graph
        | std::views::transform([](const auto& entry) { return entry.first; })
        | std::views::filter([&] (const auto& key) {
            auto range = std::views::iota(1, 4);
            return std::all_of(range.begin(), range.end(), [&](int i) { return maps[i][key] == maps[0][key]; });
        })
        | std::ranges::to<std::vector>();

    return centre[0];
}

int main() {
    std::unordered_map<int, std::unordered_set<int>> graph {};

    std::string line;

    while (std::cin >> line) {
        std::stringstream ss(line);

        std::string id_token;
        std::getline(ss, id_token, '-');
        int id = std::stoi(id_token);

        std::vector<int> targets {};
        std::string target_token;
        while (std::getline(ss, target_token, ',')) {
            targets.push_back(std::stoi(target_token));
        }

        for (int target : targets) {
            graph[id].insert(target);
            graph[target].insert(id);
        }
    }

    std::cout << part1(graph) << '\n';

    return 0;
}
