#include <algorithm>
#include <fstream>
#include <functional>
#include <generator>
#include <print>
#include <numeric>
#include <string>
#include <vector>
#include <stdexcept>
#include <set>
#include <sstream>
#include <utility>

using Button = std::function<int(int)>;
using Buttons = std::vector<Button>;

int to_oct(int n) {
    int result = 0, place = 1;
    while (n > 0) {
        result += (n % 8) * place;
        place *= 10;
        n /= 8;
    }
    return result;
}

int replace_digit(int n, char orig, char repl) {
    int result = 0, place = 1;
    do {
        int d = n % 10;
        if (d == orig - '0') d = repl - '0';
        result += d * place;
        place *= 10;
        n /= 10;
    } while (n > 0);
    return result;
}

Button button_from_string(const std::string& raw) {
    // assert shape of string is like [iasudfi]
    std::string input = raw.substr(1, raw.size()-2);
    if (input == "bksp") return [](int v) {
        return v / 10; };
    if (input == "oct") return [](int v) {
        return to_oct(v); };
    if (input[0] == '/') return [input](int v) {
        return v / std::stoi(input.substr(1)); };
    if (input[0] == '*') return [input](int v) {
        return v * std::stoi(input.substr(1)); };
    if (input.contains("->")) return [input](int v) {
        return replace_digit(v, input[0], input[3]); };
    return [input](int v) {
        return v * 10 + std::stoi(input); };
}

Buttons buttons_from_file(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) throw std::runtime_error("No such file: " + filename);

    Buttons buttons;
    std::string line;
    std::getline(file, line);

    std::istringstream ss(line);
    return std::ranges::istream_view<std::string>(ss) 
        | std::views::transform(button_from_string)
        | std::ranges::to<Buttons>();
}

void press_all(const Buttons& buttons, std::set<int>& values) {
    int x = 0;
    for (auto n : std::set<int>(values)) {
        for (auto button : buttons) {
            x = button(n);
            if (x <= 9999) values.insert(x);
        }
    }
}

int sum_combinations(const std::string& filename) {
    auto buttons = buttons_from_file(filename);
    std::set<int> unique = {0};
    size_t last = 0;
    while (last != unique.size()) {
        last = unique.size();
        press_all(buttons, unique);
        std::print("unqiue.size() = {}\n", unique.size());
    }
    return std::ranges::fold_left(unique, 0, std::plus{});
}

int main() {
    std::print("example: {}\n", sum_combinations("example"));
    std::print("{}\n", sum_combinations("input"));
}
