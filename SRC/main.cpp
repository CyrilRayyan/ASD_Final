#include "vfs.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static std::vector<std::string> tokenize(const std::string& line) {
    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string tok;
    while (iss >> tok) {
        tokens.push_back(tok);
    }
    return tokens;
}

int main() {
    VirtualFS vfs;
    std::string line;

    while (true) {
        std::cout << vfs.getCurrentPath() << " > ";
        if (!std::getline(std::cin, line)) {
            break;
        }

        std::vector<std::string> args = tokenize(line);
        if (args.empty()) {
            continue;
        }

        const std::string& cmd = args[0];
        if (cmd == "exit" || cmd == "quit") {
            break;
        } else if (cmd == "mkdir") {
            if (args.size() < 2) {
                std::cout << "Usage: mkdir <name>\n";
            } else {
                vfs.cmdMkdir(args[1]);
            }
        } else if (cmd == "touch") {
            if (args.size() < 4 || args[2] != "--size") {
                std::cout << "Usage: touch <name> --size <n>\n";
            } else {
                try {
                    long long sz = std::stoll(args[3]);
                    vfs.cmdTouch(args[1], sz);
                } catch (...) {
                    std::cout << "Error: ukuran harus berupa angka valid\n";
                }
            }
        } else if (cmd == "cd") {
            vfs.cmdCd(args.size() >= 2 ? args[1] : "/");
        } else if (cmd == "ls") {
            vfs.cmdLs(args.size() >= 2 ? args[1] : "");
        } else if (cmd == "stat") {
            if (args.size() < 2) {
                std::cout << "Usage: stat <path>\n";
            } else {
                vfs.cmdStat(args[1]);
            }
            } else if (cmd == "stat") {
            if (args.size() < 2) {
                std::cout << "Usage: stat <path>\n";
            } else {
                vfs.cmdStat(args[1]);
            }
} else if (cmd == "rm") {
            bool recursive = false;
            std::string target_path;

            for (std::size_t i = 1; i < args.size(); ++i) {
                if (args[i] == "-r" || args[i] == "--recursive") {
                    recursive = true;
                } else if (target_path.empty()) {
                    target_path = args[i];
                }
            }

            vfs.cmdRm(target_path, recursive);
        } else if (cmd == "ln") {
            std::string target;
            std::string link_path;

            for (std::size_t i = 1; i < args.size(); ++i) {
                if (args[i] == "-s") {
                    continue;
                } else if (target.empty()) {
                    target = args[i];
                } else if (link_path.empty()) {
                    link_path = args[i];
                }
            }

            if (target.empty() || link_path.empty()) {
                std::cout << "Usage: ln [-s] <target> <link_path>\n";
            } else {
                vfs.cmdLn(target, link_path);
            }
        } else {
            std::cout << "Unknown command: " << cmd << "\n";
        }
    }
    return 0;
}