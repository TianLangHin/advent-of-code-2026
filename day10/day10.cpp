#include <array>
#include <iostream>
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
    for (auto& grid : grids) {
        part1_solution *= part1(grid);
    }
    std::cout << part1_solution << '\n';

    return 0;
}
