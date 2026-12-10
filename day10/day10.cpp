#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <ranges>
#include <set>
#include <string>
#include <queue>
#include <utility>
#include <vector>

using Grid = std::vector<std::string>;

unsigned long long part1(Grid& grid) {
    std::vector<std::pair<int, int>> starts {};

    for (int row = 0; row < grid.size(); ++row) {
        for (int col = 0; col < grid[0].size(); ++col) {
            if (grid[row][col] == '@') {
                starts.push_back({row, col});
            }
        }
    }

    std::array<std::pair<int, int>, 4> directions {
        std::pair {1, 0},
        std::pair {-1, 0},
        std::pair {0, 1},
        std::pair {0, -1}
    };

    unsigned long long total = 0;

    for (auto& [start_row, start_col] : starts) {
        std::queue<std::tuple<int, int, unsigned long long>> q {};
        q.push({start_row, start_col, 0ull});

        std::vector<std::vector<bool>> visited(grid.size(), std::vector<bool>(grid[0].size(), false));

        while (!q.empty()) {
            auto [row, col, dist] = q.front();
            q.pop();
            if (grid[row][col] == 'S') {
                total += dist;
                break;
            }
            if (visited[row][col]) {
                continue;
            }

            visited[row][col] = true;

            for (auto& [row_inc, col_inc] : directions) {
                int new_row = row + row_inc;
                int new_col = col + col_inc;

                if (grid[new_row][new_col] != '#' && !visited[new_row][new_col]) {
                    q.push({new_row, new_col, dist + 1ull});
                }
            }
        }
    }

    return total;
}

unsigned long long part2(Grid& grid) {
    std::vector<std::pair<int, int>> starts {};

    for (int row = 0; row < grid.size(); ++row) {
        for (int col = 0; col < grid[0].size(); ++col) {
            if (grid[row][col] == '@') {
                starts.push_back({row, col});
            }
        }
    }

    std::array<std::pair<int, int>, 4> directions {
        std::pair {1, 0},
        std::pair {-1, 0},
        std::pair {0, 1},
        std::pair {0, -1}
    };

    auto manhattan_distance = [](std::pair<int, int> a, std::pair<int, int> b) {
        return std::abs(a.first - b.first) + std::abs(a.second - b.second);
    };

    std::vector<std::pair<int, int>> goals {};
    for (int row = 0; row < grid.size(); ++row) {
        for (int col = 0; col < grid[0].size(); ++col) {
            if (grid[row][col] == 'S') {
                goals.push_back({row, col});
            }
        }
    }

    // Use Dijkstra's from each source to find the true distance from any cell to it.
    // A visited set is not needed here since we can use the edge relaxation criteria
    // to implicitly determine whether we've considered a point or not.
    std::vector<std::vector<int>> actual_dist(grid.size(), std::vector<int>(grid[0].size(), 1000));
    for (auto& [goal_r, goal_c] : goals) {
        std::queue<std::pair<int, int>> q {};
        q.push({goal_r, goal_c});
        actual_dist[goal_r][goal_c] = 0;

        while (!q.empty()) {
            auto [row, col] = q.front();
            q.pop();

            for (auto& [row_inc, col_inc] : directions) {
                int new_row = row + row_inc;
                int new_col = col + col_inc;
                if (grid[new_row][new_col] != '#') {
                    int new_dist = actual_dist[row][col] + 1;
                    if (actual_dist[new_row][new_col] > new_dist) {
                        actual_dist[new_row][new_col] = new_dist;
                        q.push({new_row, new_col});
                    }
                }
            }
        }
    }

    using Points = std::vector<std::pair<int, int>>;
    using Item = std::tuple<int, Points, int>;

    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> q {};
    q.push({0, starts, 0ull});

    std::set<Points> visited {};

    while (!q.empty()) {
        auto [heuristic, point_list, dist] = q.top();
        q.pop();

        bool finished = std::all_of(point_list.cbegin(), point_list.cend(), [&](auto& point) {
            return grid[point.first][point.second] == 'S';
        });

        if (finished) {
            return static_cast<unsigned long long>(dist);
        }
        if (visited.contains(point_list)) {
            continue;
        }
        visited.insert(point_list);

        for (auto& [row_inc, col_inc] : directions) {
            auto new_points = point_list
                | std::views::transform([&](auto& point) -> std::pair<int, int> {
                    auto [row, col] = point;

                    int new_row = row + row_inc;
                    int new_col = col + col_inc;

                    bool row_check = 0 <= row && row < grid.size();
                    bool col_check = 0 <= col && col < grid[0].size();
                    bool can_move = row_check && col_check && grid[new_row][new_col] != '#';

                    return can_move ? std::pair {new_row, new_col} : point;
                })
                | std::ranges::to<std::vector<std::pair<int, int>>>();

            if (!visited.contains(new_points)) {
                int new_heuristic = 0;
                for (auto& p : new_points) {
                    new_heuristic = std::max(new_heuristic, actual_dist[p.first][p.second]);
                }
                q.push({new_heuristic + dist + 1ull, new_points, dist + 1ull});
            }
        }
    }

    return 0;
}

int main() {
    std::vector<Grid> grids {};

    Grid current_grid {};
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            grids.push_back(current_grid);
            current_grid = {};
        } else {
            current_grid.push_back(line);
        }
    }
    grids.push_back(current_grid);

    unsigned long long part1_solution = 1ull;
    unsigned long long part2_solution = 1ull;

    for (auto& grid : grids) {
        part1_solution *= part1(grid);
        part2_solution *= part2(grid);
    }
    std::cout << part1_solution << '\n';
    std::cout << part2_solution << '\n';

    return 0;
}
