#include <iostream>
#include <filesystem>
#include <fstream>
#include <unistd.h>
namespace fs = std::filesystem;

int main() {
    std::string cmd;
    std::cout << "File Explorer (Day 3)\n";
    while (true) {
        std::cout << fs::current_path() << " > ";
        std::getline(std::cin, cmd);
        if (cmd == "exit") break;
        else if (cmd == "ls") {
            for (auto &p : fs::directory_iterator(fs::current_path()))
                std::cout << p.path().filename().string() << "\n";
        }
        else if (cmd.rfind("create ",0)==0) {
            std::ofstream f(cmd.substr(7));
            std::cout << "File created\n";
        }
        else if (cmd.rfind("delete ",0)==0) {
            fs::remove_all(cmd.substr(7));
            std::cout << "Deleted\n";
        }
        else if (cmd.rfind("copy ",0)==0) {
            auto s=cmd.substr(5);
            auto pos=s.find(' ');
            if(pos!=std::string::npos)
                fs::copy(s.substr(0,pos), s.substr(pos+1),
                         fs::copy_options::recursive|fs::copy_options::overwrite_existing);
        }
        else if (cmd.rfind("move ",0)==0) {
            auto s=cmd.substr(5);
            auto pos=s.find(' ');
            if(pos!=std::string::npos)
                fs::rename(s.substr(0,pos), s.substr(pos+1));
        }
        else std::cout<<"Unknown\n";
    }
}
