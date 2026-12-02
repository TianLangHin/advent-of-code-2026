#include <iostream>
#include <string>
#include <unordered_map>

int part1(std::string& s) {
    std::unordered_map<char, int> colour {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };
    int pos = 0;
    int current_colour = 0;
    for (char& c : s) {
        int new_colour = colour[c];
        pos += new_colour - current_colour;
        if (new_colour <= current_colour) {
            pos += 6;
        }
        current_colour = new_colour;
    }
    return pos;
}

int part2(std::string& s) {
    std::unordered_map<char, int> waypoint_counts {};
    for (char& c : s) {
        waypoint_counts[c]++;
    }
    // The optimal solution is as follows:
    // Start going through all red waypoints first,
    // since this guarantees taking the maximum step size (6).
    // Then, you want to go through every colour of waypoints
    // in the opposite direction they're listed,
    // since you must always travel to the *next* (and not back).
    // The ideal sequence is r -> v -> b -> g -> y -> o,
    // so that the transition between each segment is 5 steps.
    // If some of the colour segments are empty, then you skip
    // the counting for that particular shift.
    // Putting waypoints of the same colour together always
    // maximises the number of 6-sized steps you can take.
    int ans = waypoint_counts['r'] * 6;
    int shift = 5;
    char waypoints[5] = {'v', 'b', 'g', 'y', 'o'};
    for (char c : waypoints) {
        if (waypoint_counts[c] == 0) {
            // The case where one colour segment is empty.
            shift -= 1;
        } else {
            ans += shift + (waypoint_counts[c] - 1) * 6;
            shift = 5;
        }
    }
    return ans;
}

int main() {
    std::string s;
    std::cin >> s;
    std::cout << part1(s) << '\n';
    std::cout << part2(s) << '\n';
    return 0;
}
