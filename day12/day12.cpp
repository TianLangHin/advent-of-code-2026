#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <optional>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

enum class ParseState {
    NewRoom, Recursive, Mundane
};

using Room = std::vector<std::string>;
using RoomPair = std::pair<Room, Room>;
using DistanceMatrix = std::array<std::array<unsigned long long, 4>, 4>;

DistanceMatrix distance_mundane(Room& room) {
    int rows = room.size();
    int cols = room[0].size();

    int mid_row = rows / 2;
    int mid_col = cols / 2;

    unsigned long long max_int = std::numeric_limits<unsigned long long>::max();

    DistanceMatrix ans {};
    for (auto& row : ans) {
        row.fill(max_int);
    }

    std::array<std::pair<int, int>, 4> endpoints {
        std::pair {mid_row, 0},      // left
        std::pair {0, mid_col},      // up
        std::pair {rows-1, mid_col}, // down
        std::pair {mid_row, cols-1}  // right
    };

    std::array<std::pair<int, int>, 4> directions {
        std::pair {-1, 0},
        std::pair {0, -1},
        std::pair {0, 1},
        std::pair {1, 0}
    };

    for (int i = 0; i < 4; ++i) {
        std::vector<std::vector<unsigned long long>> dist(rows, std::vector<unsigned long long>(cols, max_int));

        std::queue<std::pair<int, int>> q {};

        auto [start_row, start_col] = endpoints[i];
        q.push({start_row, start_col});
        dist[start_row][start_col] = 1;

        while (!q.empty()) {
            auto [row, col] = q.front();
            q.pop();

            unsigned long long new_dist = dist[row][col] + 1;

            for (auto& [row_inc, col_inc] : directions) {
                int new_row = row + row_inc;
                int new_col = col + col_inc;

                if (0 <= new_row && new_row < rows && 0 <= new_col && new_col < cols) {
                    if (room[new_row][new_col] == '.' && dist[new_row][new_col] > new_dist) {
                        dist[new_row][new_col] = new_dist;
                        q.push({new_row, new_col});
                    }
                }
            }
        }

        for (int j = 0; j < 4; ++j) {
            auto [row, col] = endpoints[j];
            ans[i][j] = dist[row][col];
        }
    }

    return ans;
}

std::unordered_map<char, DistanceMatrix> expand_recursive(
    std::unordered_map<char, RoomPair>& rooms,
    std::unordered_map<char, DistanceMatrix>& distances) {

    std::unordered_map<char, DistanceMatrix> room_distances {};

    unsigned long long max_int = std::numeric_limits<unsigned long long>::max();

    for (auto [room_name, room_pair] : rooms) {
        DistanceMatrix ans {};
        for (auto& row : ans) {
            row.fill(max_int);
        }

        auto [recursive, mundane] = room_pair;

        int rows = recursive.size();
        int cols = recursive[0].size();

        // Checks whether indices are within bounds for the larger (augmented) grid being traversed.
        auto in_bounds = [&](int i, int j) {
            return 0 <= i && i < (2 * rows + 1) && 0 <= j && j < (2 * cols + 1);
        };

        auto get_room = [&](int i, int j) {
            return recursive[(i - 1) / 2][(j - 1) / 2];
        };

        std::array<std::vector<std::pair<int, int>>, 4> edge_nodes {};
        for (int i = 1; i < 2 * rows + 1; i += 2) {
            edge_nodes[0].push_back({i, 0});        // left edge
            edge_nodes[3].push_back({i, 2 * cols}); // right edge
        }
        for (int i = 1; i < 2 * cols + 1; i += 2) {
            edge_nodes[1].push_back({0, i});        // up edge
            edge_nodes[2].push_back({2 * rows, i}); // down edge
        }

        // Contains: row move, col move,
        // distance matrix index row, distance matrix index col,
        // relevant module row move, relevant module col move
        std::array<std::tuple<int, int, int, int, int, int>, 6> horizontal_movements {
            std::tuple {0, -2, 3, 0, 0, -1},  // Left Left
            std::tuple {-1, -1, 3, 1, 0, -1}, // Left Up
            std::tuple {1, -1, 3, 2, 0, -1},  // Left Down
            std::tuple {0, 2, 0, 3, 0, 1},    // Right Right
            std::tuple {-1, 1, 0, 1, 0, 1},   // Right Up
            std::tuple {1, 1, 0, 2, 0, 1}     // Right Down
        };

        std::array<std::tuple<int, int, int, int, int, int>, 6> vertical_movements {
            std::tuple {-2, 0, 2, 1, -1, 0},  // Up Up
            std::tuple {-1, -1, 2, 0, -1, 0}, // Up Left
            std::tuple {-1, 1, 2, 3, -1, 0},  // Up Right
            std::tuple {2, 0, 1, 2, 1, 0},    // Down Down
            std::tuple {1, -1, 1, 0, 1, 0},   // Down Left
            std::tuple {1, 1, 1, 3, 1, 0}     // Down Right
        };

        for (int direction = 0; direction < 4; ++direction) {
            // In this larger dist array, every edge in between (or outside) a room is also a vertex.
            // With `N` rooms along a row/column, this makes the side length now `2*N+1`.
            std::vector<std::vector<unsigned long long>> dist(2 * rows + 1, std::vector(2 * cols + 1, max_int));

            for (auto [start_row, start_col] : edge_nodes[direction]) {

                std::queue<std::pair<int, int>> q {};
                q.push({start_row, start_col});
                dist[start_row][start_col] = 0;

                while (!q.empty()) {
                    auto [row, col] = q.front();
                    q.pop();

                    unsigned long long current_dist = dist[row][col];

                    std::array<std::tuple<int, int, int, int, int, int>, 6> movements {};
                    if (row % 2 == 1 && col % 2 == 0) {
                        movements = horizontal_movements;
                    } else if (row % 2 == 0 && col % 2 == 1) {
                        movements = vertical_movements;
                    } else {
                        std::cout << "Impossible\n";
                        std::exit(0);
                    }

                    for (int i = 0; i < 6; ++i) {
                        auto [row_inc, col_inc, dist_from, dist_to, room_row_inc, room_col_inc] = movements[i];

                        if (!in_bounds(row + room_row_inc, col + room_col_inc)) {
                            continue;
                        }

                        char room_name = get_room(row + room_row_inc, col + room_col_inc);

                        int new_row = row + row_inc;
                        int new_col = col + col_inc;

                        unsigned long long weight = distances[room_name][dist_from][dist_to];

                        // If it is possible to move through the room in this way
                        // and it improves the distance, then continue expanding.
                        if (weight < max_int && dist[new_row][new_col] > current_dist + weight) {
                            dist[new_row][new_col] = current_dist + weight;
                            q.push({new_row, new_col});
                        }
                    }
                }
            }

            // Important topological assumption: the best path through a sub-module
            // is always through the exact midpoint on every edge.
            for (int target_direction = 0; target_direction < 4; ++target_direction) {
                int length = edge_nodes[target_direction].size();
                auto [row, col] = edge_nodes[target_direction][length / 2];
                ans[direction][target_direction] = dist[row][col];
            }
        }

        room_distances[room_name] = ans;
    }

    return room_distances;
}

unsigned long long part1(std::unordered_map<char, RoomPair>& rooms) {
    std::unordered_map<char, DistanceMatrix> distances {};
    for (auto& [room_name, room_pair] : rooms) {
        auto [recursive, mundane] = room_pair;
        distances[room_name] = distance_mundane(mundane);
    }

    for (int recursion_steps = 0; recursion_steps < 9; ++recursion_steps) {
        distances = expand_recursive(rooms, distances);
    }
    return distances['T'][0][3] - 1;
}

int main() {
    std::unordered_map<char, RoomPair> rooms {};

    char room_name = '\0';
    ParseState parse_state = ParseState::NewRoom;
    std::vector<std::string> recursive_room;
    std::vector<std::string> mundane_room;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            switch (parse_state) {
                case ParseState::NewRoom:
                    parse_state = ParseState::Recursive;
                    break;
                case ParseState::Recursive:
                    parse_state = ParseState::Mundane;
                    break;
            }
        } else if (line[line.size()-1] == ':') {
            if (room_name != '\0') {
                rooms[room_name] = {recursive_room, mundane_room};
            }

            room_name = line[6];
            recursive_room.clear();
            mundane_room.clear();
            parse_state = ParseState::NewRoom;
        } else {
            if (parse_state == ParseState::Recursive) {
                recursive_room.push_back(line);
            } else if (parse_state == ParseState::Mundane) {
                mundane_room.push_back(line);
            }
        }
    }

    rooms[room_name] = {recursive_room, mundane_room};

    std::cout << part1(rooms) << '\n';

    return 0;
}
