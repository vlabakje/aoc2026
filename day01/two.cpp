#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>
#include <ranges>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>

std::vector<int> ids_from_file(const std::string& filename) {
	std::ifstream file(filename);
	if (!file) throw std::runtime_error("No such file: " + filename);

	std::vector<int> output;
    int x;
	for (std::string line; std::getline(file, line); ) {
		std::istringstream ss(line);
        if (ss >> x) output.push_back(x);
	}
	file.close();
	return output;
}

std::unordered_map<int, int> count_frequencies(const std::vector<int>& ids) {
    std::unordered_map<int, int> counts;
    for (auto id: ids) counts[id]++;
    return counts;
}

int sum_bottom_three(const std::string& filename){
    std::unordered_map<int, int> frequencies = count_frequencies(ids_from_file(filename));
    auto items = frequencies | std::ranges::to<std::vector<std::pair<int, int>>>();
    std::ranges::sort(items, std::less{}, &std::pair<int, int>::second);
    auto top3 = items | std::views::take(3) | std::views::keys | std::ranges::to<std::vector<int>>();
    return std::ranges::fold_left(top3, 1, std::multiplies{});
}

int main() {
	std::cout << sum_bottom_three("example") << std::endl;
	std::cout << sum_bottom_three("input") << std::endl;
	return 0;
}
