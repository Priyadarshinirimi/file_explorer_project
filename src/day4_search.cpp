#include <iostream>
#include <filesystem>
namespace fs = std::filesystem;
void search(const std::string &pattern, const std::string &base=".") {
    for (auto &p : fs::recursive_directory_iterator(base))
        if (p.path().filename().string().find(pattern) != std::string::npos)
            std::cout << p.path() << "\n";
}
int main() {
    std::string cmd;
    std::cout << "File Explorer (Day 4)\n";
    while (true) {
        std::cout << fs::current_path() << " > ";
        std::getline(std::cin, cmd);
        if (cmd=="exit") break;
        else if (cmd.rfind("search ",0)==0) search(cmd.substr(7));
        else std::cout<<"Use: search <pattern>\n";
    }
}
