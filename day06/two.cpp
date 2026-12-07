#include <algorithm>
#include <cmath>
#include <fstream>
#include <functional>
#include <generator>
#include <print>
#include <map>
#include <numeric>
#include <string>
#include <vector>
#include <stdexcept>
#include <set>
#include <sstream>
#include <utility>

using Light = std::set<int>;
using Lights = std::map<int, Light>;
using Grid = std::vector<std::vector<int>>;

Lights lights_from_file(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) throw std::runtime_error("No such file: " + filename);

    int light = 0, neigh = 0;

    Lights lights;
    for (std::string line; std::getline(file, line); ) {
        if (line.empty()) continue;
        auto dash = line.find('-');
        std::from_chars(line.data(), line.data() + dash, light);
        std::istringstream ss(line.substr(dash + 1));
        for (std::string tok; std::getline(ss, tok, ','); ) {
            neigh = std::stoi(tok);
            lights[light].insert(neigh);
            lights[neigh].insert(light);
        }
    }
    return lights;
}

int find_common_neigh(const Lights& lights, const std::set<int>& placed, int a, int b) {
    std::vector<int> inter;
    std::ranges::set_intersection(lights.at(a), lights.at(b), std::back_inserter(inter));
    std::erase_if(inter, [&](int v) { return placed.contains(v); });
    //std::print("find_common_neigh a={} b={} inter={}\n", a, b, inter);
    if (inter.size() != 1) throw std::runtime_error("unable to find unique common neigh");
    return inter[0];
}

int find_corner_neigh(const Lights& lights, const std::set<int>& placed, int a) {
    auto inter = lights.at(a) | std::ranges::to<std::vector<int>>();
    std::erase_if(inter, [&](int v) { return placed.contains(v); });
    if (inter.size() != 1) throw std::runtime_error("unable to find unique corner neigh");
    return inter[0];
}

Grid make_grid(const Lights& lights) {
    auto gridsize = (int) std::sqrt(lights.size());
    Grid grid(gridsize, std::vector<int>(gridsize, 0));
    std::set<int> placed; // keep track of which lights we've placed
    auto place = [&](int x, int y, int value) { grid[y][x] = value; placed.insert(value); };
    // find the first light that only has two neighbors, it's a corner
    auto it = std::ranges::find_if(lights, [](const auto& kv) { return kv.second.size() == 2; });
    if (it == lights.end()) throw std::runtime_error("unable to find first corner");
    int corner1 = it->first;
    auto neighs = it->second.begin();
    // place it top-right, follow one side all the way to the next corner
    place(0, 0, corner1);
    place(0, 1, *neighs);
    place(1, 0, *(++neighs));
    // place the corner
    place(1, 1, find_common_neigh(lights, placed, grid[0][1], grid[1][0]));
    // loop through the rest of the corners
    for (int corner = 2; corner < gridsize; corner++) {
        // x part
        place(0, corner, find_corner_neigh(lights, placed, grid[corner-1][0]));
        for (int x = 1; x < corner; x++) 
            place(x, corner, find_common_neigh(lights, placed, grid[corner-1][x], grid[corner][x-1]));
        // y part
        place(corner, 0, find_corner_neigh(lights, placed, grid[0][corner-1]));
        for (int y = 1; y < corner; y++) 
            place(corner, y, find_common_neigh(lights, placed, grid[y][corner-1], grid[y-1][corner]));
        // corner
        place(corner, corner, find_common_neigh(lights, placed, grid[corner-1][corner], grid[corner][corner-1]));
    }
    //std::print("grid: {}\n", grid);
    return grid;
}

std::pair<int, int> find_cell(const Grid& grid, int value) {
    for (int row = 0; row < (int) grid.size(); row++)
        for (int col = 0; col < (int) grid.size(); col++)
            if (grid[col][row] == value) return std::pair<int, int>(col, row);
    return std::pair<int, int>(-1, -1);
}

int find_center(const std::string& filename) {
    auto lights = lights_from_file(filename);
    auto gridsize = (int) std::sqrt(lights.size());
    auto grid = make_grid(lights);
    std::print("size of lights {} sqrt {}\n", lights.size(), gridsize);
    std::print("1: {}\n", find_cell(grid, 1));
    std::print("2: {}\n", find_cell(grid, 2));
    std::print("3: {}\n", find_cell(grid, 3));
    std::print("2026: {}\n", find_cell(grid, 2026));
    /**
     * completed on paper using a gauss grid
     * 2026 = 42,55
     */
    return grid[gridsize/2][gridsize/2];
}

int main() {
    //std::print("example: {}\n", find_center("example"));
    std::print("{}\n", find_center("input"));
}
