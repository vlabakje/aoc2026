#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>
#include <ranges>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>

using Instructions = std::vector<char>;

Instructions instr_from_file(const std::string& filename) {
	std::ifstream file(filename);
	if (!file) throw std::runtime_error("No such file: " + filename);

    std::string line;
    std::getline(file, line);

    return line | std::ranges::to<std::vector<char>>();
}

int total_distance(const std::string& filename){
    // reference order roygbv start is r
    // b -> y
    // 4 -> 2
    Instructions instr = instr_from_file(filename);
    std::string order = "roygbv";
    int total = 0, current = 0, next = 0; // start at red
    for (auto i: instr ){
        next = order.find(i);
        if (next > current) total += next - current;
        if (next < current) total += (6-current) + next;
        if (next == current) total += 6;
        // std::cout << "instruction " << i << " total " << total << std::endl;
        current = next;
    }
    return total;
}

int main() {
	std::cout << total_distance("example") << std::endl;
	std::cout << total_distance("example2") << std::endl;
	std::cout << total_distance("example3") << std::endl;
	std::cout << total_distance("input") << std::endl;
	return 0;
}
