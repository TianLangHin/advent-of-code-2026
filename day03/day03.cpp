#include <iostream>
#include <string>
#include <unordered_set>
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

    return 0;
}
