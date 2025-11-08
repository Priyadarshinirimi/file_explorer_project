#include <iostream>
#include <filesystem>
#include <unistd.h>
namespace fs = std::filesystem;

int main() {
    std::string cmd;
    std::cout << "Simple File Explorer (Day 2)\n";
    while (true) {
        std::cout << fs::current_path() << " > ";
        std::getline(std::cin, cmd);
        if (cmd == "exit") break;
        else if (cmd == "pwd") std::cout << fs::current_path() << "\n";
        else if (cmd == "ls") {
            for (auto &p : fs::directory_iterator(fs::current_path()))
                std::cout << p.path().filename().string() << "\n";
        }
        else if (cmd.rfind("cd ", 0) == 0) {
            std::string dir = cmd.substr(3);
            if (chdir(dir.c_str()) != 0) perror("cd");
        }
        else std::cout << "Unknown command\n";
    }
}
