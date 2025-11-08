#include <iostream>
#include <filesystem>
namespace fs = std::filesystem;

int main() {
    std::string path = ".";
    std::cout << "Listing files in: " << fs::absolute(path) << "\n";
    for (const auto &entry : fs::directory_iterator(path))
        std::cout << entry.path().filename().string() << "\n";
}
