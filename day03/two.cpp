#include <fstream>
#include <print>
#include <string>
#include <vector>
#include <stdexcept>
#include <utility>

using Grid = std::vector<std::string>;

Grid grid_from_file(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) throw std::runtime_error("No such file: " + filename);

    Grid grid;
    for (std::string line; std::getline(file, line); )
        if (!line.empty()) grid.push_back(line);
    return grid;
}

char at(const Grid& grid, int x, int y) {
    if (y < 0 || y >= (int)grid.size()) return '\0';
    if (x < 0 || x >= (int)grid[y].size()) return '\0';
    return grid[y][x];
}

int num_squares(const std::string& filename) {
    auto grid = grid_from_file(filename);
    int count = 0;
    // loop through from the top left corner
    for (int x=0; x < (int) grid[0].size()-1; x++) {
        for (int y=0; y < (int) grid.size(); y++) {
            if (at(grid, x, y) != '#') continue;
            // for every # identify all # right from that one
            // part 2 also look at all y's down from here
            for (int x2 = x+1; x2 < (int) grid[0].size(); x2++) {
                for (int y2 = y; y2 < (int) grid.size(); y2++) {
                    if (at(grid, x2, y2) != '#') continue;
                    // for this pair check if there are points to complete a square from this topside.
                    int x3 = x  + (y2 - y);
                    int y3 = y  - (x2 - x);
                    int x4 = x2 + (y2 - y);
                    int y4 = y2 - (x2 - x);
                    if (at(grid, x3, y3) == '#' &&
                        at(grid, x4, y4) == '#') count++;
                }
            }
        }
    }
    return count;
}

int main() {
    std::print("six: {}\n", num_squares("two-six"));
    std::print("five: {}\n", num_squares("two-five"));
    std::print("196: {}\n", num_squares("two-196"));
    std::print("{}\n", num_squares("input"));
}
