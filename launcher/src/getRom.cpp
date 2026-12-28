#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <windows.h>

namespace fs = std::filesystem;

fs::path GetRomPath(const std::filesystem::path &lastGameTxt) {
    std::ifstream file(lastGameTxt, std::ios::binary);

    if (!file)
        return {};
    std::string line;
    if (!std::getline(file, line)) return {}; // getline fait une copie des char
    if (!line.empty() && line.back() == '\r') line.pop_back();

    fs::path path(std::u8string(line.begin(), line.end()));
    std::error_code ec;
    if (!fs::exists(path, ec)) return {};

    return path;
}