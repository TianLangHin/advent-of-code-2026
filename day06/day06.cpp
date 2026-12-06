#include <algorithm>
#include <iostream>
#include <numeric>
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

std::vector<std::vector<int>> matmul(std::vector<std::vector<int>>& a, std::vector<std::vector<int>>& b) {
    std::vector<std::vector<int>> ans(a.size(), std::vector<int>(b[0].size(), 0));
    for (int i = 0; i < a.size(); ++i) {
        for (int j = 0; j < b[0].size(); ++j) {
            for (int k = 0; k < b.size(); ++k) {
                ans[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    return ans;
}

std::pair<int, int> part2(std::unordered_map<int, std::unordered_set<int>>& graph) {
    auto corners = graph
        | std::views::filter([](const auto& entry) { return entry.second.size() == 2; })
        | std::views::transform([](const auto& entry) { return entry.first; })
        | std::ranges::to<std::vector>();

    auto maps = corners
        | std::views::transform([&](const auto& corner) { return bfs(graph, corner); })
        | std::ranges::to<std::vector>();

    std::vector<int> corner_indices(4);
    std::iota(corner_indices.begin(), corner_indices.end(), 0);
    std::sort(corner_indices.begin(), corner_indices.end(), [&](int c1, int c2) {
        return maps[0][corners[c1]] < maps[0][corners[c2]];
    });

    int anchor = corners[corner_indices[0]];
    int x_corner = corners[corner_indices[1]];
    int y_corner = corners[corner_indices[2]];

    int x_length = maps[0][x_corner];
    int y_length = maps[0][y_corner];

    std::vector<int> x(3);
    std::vector<int> y(3);

    for (int target = 1; target <= 3; ++target) {
        x[target - 1] = (maps[0][target] + maps[corner_indices[2]][target] - y_length) / 2;
        y[target - 1] = (maps[0][target] + maps[corner_indices[1]][target] - x_length) / 2;
    }

    int det = (x[0] * y[1] + x[1] * y[2] + x[2] * y[0]) - (x[0] * y[2] + x[1] * y[0] + x[2] * y[1]);

    std::vector<std::vector<int>> m {
        { y[1] - y[2], -x[1] + x[2], x[1]*y[2] - x[2]*y[1] },
        { -y[0] + y[2], x[0] - x[2], -x[0]*y[2] + x[2]*y[0] },
        { y[0] - y[1], -x[0] + x[1], x[0]*y[1] - x[1]*y[0] }
    };

    std::vector<std::vector<int>> targets {
        {47, 29, 56},
        {30, 59, 35}
    };

    std::vector<std::vector<int>> transformation = matmul(targets, m);
    for (auto& row : transformation) {
        for (auto& c : row) {
            c /= det;
        }
    }

    int target = 2026;
    std::vector<std::vector<int>> target_point {
        std::vector { (maps[0][target] + maps[corner_indices[2]][target] - y_length) / 2 },
        std::vector { (maps[0][target] + maps[corner_indices[1]][target] - x_length) / 2 },
        std::vector { 1 }
    };

    std::vector<std::vector<int>> ans = matmul(transformation, target_point);

    return std::pair {ans[0][0], ans[1][0]};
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
    auto [x, y] = part2(graph);
    std::cout << x << ',' << y << '\n';

    return 0;
}
