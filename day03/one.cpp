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
            for (int x2 = x+1; x2 < (int) grid[0].size(); x2++) {
                if (at(grid, x2, y) != '#') continue;
                // for this pair check if there are points to complete a square from this topside.
                int length = x2 - x;
                if (at(grid, x, y+length) == '#' &&
                    at(grid, x2, y+length) == '#') count++;
            }
        }
    }
    return count;
}

int main() {
    std::print("two: {}\n", num_squares("example"));
    std::print("five: {}\n", num_squares("five"));
    std::print("thirty: {}\n", num_squares("thirty"));
    std::print("{}\n", num_squares("input"));
}
