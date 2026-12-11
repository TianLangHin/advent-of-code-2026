#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Command {
    bool add;
    long long operand;
    std::optional<std::pair<bool, long long>> guard;
};

long long part1(std::vector<Command>& cmds) {
    long long acc = 2026;

    auto check = [&](long long value, std::pair<bool, long long> comp) {
        auto [lt, operand] = comp;
        return lt ? value < operand : value > operand;
    };

    for (auto& cmd : cmds) {
        auto [add, operand, guard] = cmd;
        if (!guard.has_value() || check(acc, guard.value())) {
            acc = add ? acc + operand : operand - acc;
        }
    }

    return acc;
}

int main() {
    std::vector<Command> cmds {};

    std::string line;
    while (std::getline(std::cin, line)) {
        std::stringstream ss(line);
        std::string token;

        std::getline(ss, token, ' ');
        std::getline(ss, token, ' ');

        std::string op1, op_type, op2;
        std::string guard1, guard2;

        std::getline(ss, op1, ' ');
        std::getline(ss, op_type, ' ');
        std::getline(ss, op2, ' ');

        Command cmd {};

        if (op_type == "+") {
            cmd.add = true;
            cmd.operand = std::stoll(op2);
            cmd.guard = std::nullopt;
        } else if (op_type == "-") {
            cmd.add = false;
            cmd.operand = std::stoll(op1);
            cmd.guard = std::nullopt;
        }

        std::string guard_token;
        std::getline(ss, guard_token, ' ');
        if (!guard_token.empty()) {
            // read "acc"
            std::getline(ss, guard_token, ' ');

            std::string comparison;
            std::string guard_value;

            std::getline(ss, comparison, ' ');
            std::getline(ss, guard_value);

            std::pair<bool, long long> guard {comparison == "<", std::stoll(guard_value)};
            cmd.guard = std::optional {guard};
        }

        cmds.push_back(cmd);
    }

    std::cout << part1(cmds) << '\n';

    return 0;
}
