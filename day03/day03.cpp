#include <iostream>
#include <string>
#include <utility>
#include <vector>

int part1(std::vector<std::vector<bool>>& grid) {
    std::vector<std::vector<int>> points {};
    for (auto& row : grid) {
        std::vector<int> points_row {};
        for (std::size_t i = 0; i < row.size(); ++i) {
            if (row[i]) {
                points_row.push_back(i);
            }
        }
        points.push_back(points_row);
    }

    int total = 0;
    for (std::size_t row_num = 0; row_num < points.size(); ++row_num) {
        for (int& p1 : points[row_num]) {
            for (int& p2 : points[row_num]) {
                if (p1 >= p2) {
                    continue;
                }
                // Check if there is a valid row that makes a square for this size.
                int side_length = p2 - p1;
                if (row_num + side_length >= points.size()) {
                    continue;
                }
                // Check if there are points to make it a square.
                // Use the original boolean 2D grid here.
                if (grid[row_num + side_length][p1] && grid[row_num + side_length][p2]) {
                    ++total;
                }
            }
        }
    }

    return total;
}

int part2(std::vector<std::vector<bool>>& grid) {
    std::vector<std::pair<int, int>> points {};
    for (std::size_t i = 0; i < grid.size(); ++i) {
        for (std::size_t j = 0; j < grid[0].size(); ++j) {
            if (grid[i][j]) {
                points.push_back({ i, j });
            }
        }
    }

    int total = 0;
    for (auto& p1 : points) {
        for (auto& p2 : points) {
            if (p1 >= p2) {
                continue;
            }
            int row_dist = p2.first - p1.first;
            int col_dist = p2.second - p1.second;
            std::pair<int, int> target1 { p1.first - col_dist, p1.second + row_dist };
            std::pair<int, int> target2 { p2.first - col_dist, p2.second + row_dist };

            // Check out of bounds.
            // First for row:
            if (target1.first < 0 || target1.first >= grid.size() || target2.first < 0 || target2.first >= grid.size()) {
                continue;
            }
            // Next for column:
            if (target1.second < 0 || target1.second >= grid[0].size() || target2.second < 0 || target2.second >= grid.size()) {
                continue;
            }

            if (grid[target1.first][target1.second] && grid[target2.first][target2.second]) {
                ++total;
            }
        }
    }

    // There is still double-counting since we always end up counting one pair of orthogonal edges for each square.
    return total / 2;
}

int main() {
    std::vector<std::vector<bool>> grid {};
    std::string line;

    while (std::cin >> line) {
        std::vector<bool> row {};
        for (char& c : line) {
            row.push_back(c == '#');
        }
        grid.push_back(row);
    }

    std::cout << part1(grid) << '\n';
    std::cout << part2(grid) << '\n';

    return 0;
}
