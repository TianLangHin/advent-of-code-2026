#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

int pack(int row, int col) {
    return (row << 8) | col;
}

std::pair<int, int> unpack(int pair) {
    return { pair >> 8, pair & 255 };
}

struct Directions {
    std::array<bool, 4> include;
    std::array<bool, 4> exclude;

    std::array<bool, 4> possibilities() {
        std::array<bool, 4> possible {};
        for (int i = 0; i < 4; ++i) {
            possible[i] = include[i] | !exclude[i];
        }
        return possible;
    }

    int total_includes() {
        return std::count(include.begin(), include.end(), true);
    }

    int total_excludes() {
        return std::count(exclude.begin(), exclude.end(), true);
    }

    int include_bitmap() {
        return ((int)include[0] << 3) | ((int)include[1] << 2) | ((int)include[2] << 1) | (int)include[3];
    }

    int exclude_bitmap() {
        return ((int)exclude[0] << 3) | ((int)exclude[1] << 2) | ((int)exclude[2] << 1) | (int)exclude[3];
    }
};

unsigned long long part1(std::vector<std::vector<char>>& grid) {
    std::array<std::pair<int, int>, 4> index_to_offset {
        std::pair {-1, 0}, // up
        std::pair {1, 0},  // down
        std::pair {0, -1}, // left
        std::pair {0, 1}   // right
    };

    std::array<std::unordered_set<char>, 4> index_to_include {
        std::unordered_set {'|', 'F', '7'},
        std::unordered_set {'|', 'L', 'J'},
        std::unordered_set {'-', 'L', 'F'},
        std::unordered_set {'-', '7', 'J'}
    };

    std::array<std::unordered_set<char>, 4> index_to_exclude {
        std::unordered_set {'L', 'J', '#', '-'},
        std::unordered_set {'F', '7', '#', '-'},
        std::unordered_set {'J', '7', '#', '|'},
        std::unordered_set {'F', 'L', '#', '|'}
    };

    std::unordered_map<int, char> bitmap_to_tile {
        {0b0011, '-'},
        {0b0101, 'F'},
        {0b1001, 'L'},
        {0b1010, 'J'},
        {0b1100, '|'},
        {0b0110, '7'}
    };

    auto check = [&](int r, int c, int direction) -> std::pair<bool, bool> {
        auto [row_inc, col_inc] = index_to_offset[direction];
        int row = r + row_inc;
        int col = c + col_inc;

        bool include = false;
        bool exclude = false;

        if (row < 0 || row >= grid.size()) {
            exclude = true;
            return {include, exclude};
        }
        if (col < 0 || col >= grid[0].size()) {
            exclude = true;
            return {include, exclude};
        }

        if (index_to_include[direction].contains(grid[row][col])) {
            include = true;
        } else if (index_to_exclude[direction].contains(grid[row][col])) {
            exclude = true;
        }

        return {include, exclude};
    };

    bool keep_going = true;
    while (keep_going) {
        std::unordered_map<int, Directions> indices {};
        for (int i = 0; i < grid.size(); ++i) {
            for (int j = 0; j < grid[0].size(); ++j) {
                if (grid[i][j] == '.') {
                    int packed_index = pack(i, j);
                    Directions directions {};
                    for (int k = 0; k < 4; ++k) {
                        auto [inc, exc] = check(i, j, k);
                        directions.include[k] = inc;
                        directions.exclude[k] = exc;
                    }
                    indices[packed_index] = directions;
                }
            }
        }

        std::unordered_map<int, char> insertions {};
        std::vector<int> removed_indices {};
        for (auto& [packed_index, directions] : indices) {
            if (directions.total_includes() == 2) {
                char c = bitmap_to_tile[directions.include_bitmap()];
                insertions[packed_index] = c;
                removed_indices.push_back(packed_index);
            } else if (directions.total_excludes() == 2) {
                char c = bitmap_to_tile[0xf ^ directions.exclude_bitmap()];
                insertions[packed_index] = c;
                removed_indices.push_back(packed_index);
            }
        }

        for (auto& [packed_index, tile] : insertions) {
            auto [row, col] = unpack(packed_index);
            grid[row][col] = tile;

        }

        keep_going = insertions.size() > 0;
    }

    std::unordered_map<char, unsigned long long> tile_to_cost {
        {'|', 2ull}, {'-', 3ull}, {'F', 5ull}, {'7', 7ull}, {'L', 11ull}, {'J', 13ull}
    };

    unsigned long long total = 0ull;
    for (unsigned long long row = 0; row < grid.size(); ++row) {
        for (unsigned long long col = 0; col < grid[0].size(); ++col) {
            if (grid[row][col] != '.' && grid[row][col] != '#') {
                total += tile_to_cost[grid[row][col]] * (1 + row + 1000 * col);
            }
        }
    }

    return total;
}

int main() {
    std::vector<std::vector<char>> grid {};
    std::string line;
    while (std::cin >> line) {
        grid.emplace_back(line.begin(), line.end());
    }

    std::cout << part1(grid) << '\n';

    return 0;
}
