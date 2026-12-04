#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>
#include <print>
#include <ranges>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>

using Lines = std::vector<std::string>;

Lines lines_from_file(const std::string& filename) {
	std::ifstream file(filename);
	if (!file) throw std::runtime_error("No such file: " + filename);

	Lines lines;
    for (std::string line; std::getline(file, line); )
        if (!line.empty()) lines.push_back(line);
    return lines;
}

bool match(const std::string& line, const std::string pattern) {
    // given a pattern that only consists of letters
    // see if repeating it matches string line, ignoring any ?
    // std::print("try match {} {} n={}\n", line, pattern, pattern.size());
    for (int i=0; i < (int)line.size(); i++) {
        if (line[i] == '?' ) continue;
        if (line[i] != pattern[i % pattern.size()]) return false;
    }
    //std::print("found match {} {} n={}\n", line, pattern, pattern.size());
    return true;
}

bool try_pattern_size(const std::string& line, const std::string& base, int size) {
    // loop through all possible patterns of size and return true if one matches
    const std::string colors = "roygbv";
    if ((int)base.size() == size) return match(line, base);
    // is the next digit a given or a ?
    if (line[base.size()] != '?') return try_pattern_size(line, base + line[base.size()], size);
    // it is a ? so loop through given digits
    for (auto c : colors) if (try_pattern_size(line, base + c, size)) return true;
    return false;
}

int min_keypresses(const std::string& line){
    for (int i = 1; i < (int)line.size(); i++) {
        // can we find a pattern that matches this string?
        if (try_pattern_size(line, "", i)) return i;
    }
    //std::print("no pattern found for {}\n", line);
    return line.size();  // if we didn't find a smaller pattern, this is the worst case
}

int sum_keypresses(const std::string& filename){
    Lines lines = lines_from_file(filename);
    int total = 0;
    for (auto line : lines) {
        total += min_keypresses(line);
    };
    return total;
}

int main() {
    std::print("total: {}\n", sum_keypresses("example"));
    std::print("total: {}\n", sum_keypresses("input"));
	return 0;
}
