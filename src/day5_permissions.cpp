#include <iostream>
#include <filesystem>
#include <sys/stat.h>
namespace fs = std::filesystem;

std::string perms(fs::perms p){
    std::string s;
    s += (p & fs::perms::owner_read)  != fs::perms::none ? 'r':'-';
    s += (p & fs::perms::owner_write) != fs::perms::none ? 'w':'-';
    s += (p & fs::perms::owner_exec)  != fs::perms::none ? 'x':'-';
    s += (p & fs::perms::group_read)  != fs::perms::none ? 'r':'-';
    s += (p & fs::perms::group_write) != fs::perms::none ? 'w':'-';
    s += (p & fs::perms::group_exec)  != fs::perms::none ? 'x':'-';
    s += (p & fs::perms::others_read) != fs::perms::none ? 'r':'-';
    s += (p & fs::perms::others_write)!= fs::perms::none ? 'w':'-';
    s += (p & fs::perms::others_exec) != fs::perms::none ? 'x':'-';
    return s;
}

int main(){
    std::string cmd;
    std::cout << "File Explorer (Day 5)\n";
    while(true){
        std::cout << fs::current_path() << " > ";
        std::getline(std::cin, cmd);
        if(cmd=="exit") break;
        else if(cmd.rfind("stat ",0)==0){
            auto path=cmd.substr(5);
            auto st=fs::status(path);
            std::cout<<path<<" permissions: "<<perms(st.permissions())<<"\n";
        }
        else if(cmd.rfind("chmod ",0)==0){
            auto s=cmd.substr(6); auto sp=s.find(' ');
            if(sp==std::string::npos){std::cout<<"chmod <octal> <file>\n";continue;}
            int mode=std::stoi(s.substr(0,sp),nullptr,8);
            std::string file=s.substr(sp+1);
            if(chmod(file.c_str(),mode)!=0) perror("chmod");
            else std::cout<<"Permissions changed\n";
        }
        else std::cout<<"Use: stat <file> or chmod <octal> <file>\n";
    }
}
