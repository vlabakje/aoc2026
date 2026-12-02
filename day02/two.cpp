#include <algorithm>
#include <iostream>
#include <fstream>
#include <print>
#include <ranges>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using Instructions = std::vector<char>;
using Frequencies = std::unordered_map<char, int>;

Instructions instr_from_file(const std::string& filename) {
	std::ifstream file(filename);
	if (!file) throw std::runtime_error("No such file: " + filename);

    std::string line;
    std::getline(file, line);

    return line | std::ranges::to<std::vector<char>>();
}

Frequencies count_frequencies(const Instructions& instr) {
    Frequencies counts;
    for (auto i: instr) counts[i]++;
    return counts;
}

int total_distance(const std::string& filename){
    Instructions instr = instr_from_file(filename);
    Frequencies freqs = count_frequencies(instr);
    std::string order = "roygbv";
    const int order_length = (int) order.length();
    int total = 0, current = 0; // start at red
    while (std::ranges::any_of(freqs, [](const auto& kv){return kv.second > 0;})) {
        // given the current position we walk backwards until we find a freq > 0, wrapping around 6
        int i = 0, step = 0;
        for (; step < order_length; step++) {
            i = ((current - step) % order_length + order_length) % order_length;
            if (freqs[order[i]] > 0) break;
        }
        if (step == (int)order.length()) break; // guard against nothing found
        // increment total by the jump and decrement freq
        total += ((i - current - 1) % order_length + order_length) % order_length + 1;
        // increment total by 6*freq and set freq to 0
        total += order_length * (freqs[order[i]] - 1);
        std::print("debug: {}, {}, {}\n", total, order[i], freqs);
        freqs[order[i]] = 0;
        current = i;
    }
    std::print("sanity check: {}\n", freqs);
    return total;
}

int main() {
	std::cout << total_distance("example7") << std::endl;
	std::cout << total_distance("example4") << std::endl;
	std::cout << total_distance("example5") << std::endl;
	std::cout << total_distance("example6") << std::endl;
	std::cout << total_distance("input") << std::endl;
	return 0;
}
