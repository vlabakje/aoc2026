#include <algorithm>
#include <cmath>
#include <fstream>
#include <print>
#include <string>
#include <stdexcept>

struct Config {
    std::string seed;
    int64_t password_start;
    int password_length;
};

Config read_config(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) throw std::runtime_error("No such file: " + filename);

    Config cfg;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        auto colon = line.find(':');
        if (colon == std::string::npos) throw std::runtime_error("bad line: " + line);
        std::string key = line.substr(0, colon);
        std::string val = line.substr(colon + 2);   // skip ": "
        if (key == "Seed")              cfg.seed = val;
        else if (key == "Password start")  cfg.password_start  = std::stoi(val);
        else if (key == "Password length") cfg.password_length = std::stoi(val);
        else throw std::runtime_error("unknown key: " + key);
    }
    return cfg;
}

int64_t tri(int64_t k) {
    return k * (k + 1) / 2;
}

int64_t seed_index_at(int64_t p, int seed_length) {
    while (p >= seed_length) {
        int64_t q = p - seed_length;
        int64_t k = (int64_t)((std::sqrt(8.0 * q + 1.0) -1.0 ) / 2.0);
        while (tri(k+1) <= q) ++k;
        while (tri(k) > q) --k;
        int64_t j = q - tri(k); // offset
        p = 2 * k -j; // source of char
    }
    return (int) p;
}

char seed_char_for_position(int64_t n, const std::string& seed) {
    return seed[seed_index_at(n - 1, (int)seed.size())];
}

std::string password_from_file(const std::string& filename) {
    auto config = read_config(filename);
    // part 2 change
    config.password_start += 100000000000000;
    std::string password;
    for (int i = 0; i < config.password_length; i++) {
        password += seed_char_for_position(config.password_start + i, config.seed);
    }
    return password;
}


int main() {
    std::print("example: {}\n", password_from_file("example"));
    std::print("input: {}\n", password_from_file("input"));
    return 0;
}
