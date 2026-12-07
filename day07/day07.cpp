#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

enum class PositionType {
    Absolute,
    Relative,
    Between
};

struct Position {
    PositionType pt;
    int x;
    int y;
    std::string ref1;
    std::string ref2;
};

using Positions = std::unordered_map<std::string, Position>;
using Memo = std::unordered_map<std::string, std::pair<int, int>>;

std::pair<int, int> solve(std::string& name, Positions& positions, Memo& memo) {
    if (memo.contains(name)) {
        return memo[name];
    }
    Position pos = positions[name];
    if (pos.pt == PositionType::Absolute) {
        memo[name] = { pos.x, pos.y };
    } else if (pos.pt == PositionType::Relative) {
        auto [x, y] = solve(pos.ref1, positions, memo);
        memo[name] = { x + pos.x, y + pos.y };
    } else {
        auto [x1, y1] = solve(pos.ref1, positions, memo);
        auto [x2, y2] = solve(pos.ref2, positions, memo);
        memo[name] = {
            (x1 + x2) / 2,
            (y1 + y2) / 2
        };
    }
    return memo[name];
}

std::pair<int, int> part1(Positions& positions) {
    Memo memo {};
    std::string s = "SHOVEL";
    return solve(s, positions, memo);
}

int main() {
    std::unordered_map<std::string, Position> positions {};

    std::string line;
    while (std::getline(std::cin, line)) {
        std::stringstream ss(line);

        std::string location;
        std::getline(ss, location, ' ');

        std::string positioning;
        // Read the word "is" first.
        std::getline(ss, positioning, ' ');
        std::getline(ss, positioning, ' ');

        if (positioning == "at") {
            std::string x, y;
            std::getline(ss, x, ',');
            std::getline(ss, y);

            positions[location] = Position {
                .pt = PositionType::Absolute,
                .x = std::stoi(x),
                .y = std::stoi(y),
                .ref1 = "",
                .ref2 = ""
            };

        } else if (positioning == "between") {
            std::string ref1, ref2;
            std::getline(ss, ref1, ' ');
            // Read the word "and" first.
            std::getline(ss, ref2, ' ');
            std::getline(ss, ref2);

            positions[location] = Position {
                .pt = PositionType::Between,
                .x = 0,
                .y = 0,
                .ref1 = ref1,
                .ref2 = ref2
            };

        } else {
            // This is the "from" case.

            std::string x, y, ref;
            std::stringstream coord_ss(positioning);

            std::getline(coord_ss, x, ',');
            std::getline(coord_ss, y);

            // Read the word "from" first.
            std::getline(ss, ref, ' ');
            std::getline(ss, ref);

            positions[location] = Position {
                .pt = PositionType::Relative,
                .x = std::stoi(x),
                .y = std::stoi(y),
                .ref1 = ref,
                .ref2 = ""
            };
        }
    }

    auto [x, y] = part1(positions);
    std::cout << x << ',' << y << '\n';

    return 0;
}
