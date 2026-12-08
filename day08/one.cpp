#include <algorithm>
#include <fstream>
#include <print>
#include <string>
#include <stdexcept>

struct Config {
    std::string seed;
    int password_start;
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

std::string password_from_file(const std::string& filename) {
    auto config = read_config(filename);
    std::string password = {config.seed};
    for (int n = 1; (int) password.size() < (config.password_start + config.password_length); n++) {
        // do a round of password lengthening
        std::string part = password.substr(n - 1, n);
        std::reverse(part.begin(), part.end());
        password += part;
        // std::print("round {}: {}\n", n, password);
    }
    return password.substr(config.password_start - 1, config.password_length);
}


int main() {
    std::print("example: {}\n", password_from_file("example"));
    std::print("input: {}\n", password_from_file("input"));
    return 0;
}
