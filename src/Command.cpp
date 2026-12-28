#include "Command.hpp"

bool Command::read() {
    while (std::cin) {
        command.clear();
        pos = 0;
        bool valid = true;
        char c;
        while (std::cin.get(c) && c != '\n' && c != '\r') command += c;
        if (hasmore()) return true;
    }
    return false;
}

void Command::invalid() {
    std::cout << "Invalid" << std::endl;
}

std::string Command::get() {
    while (pos < command.size() && command[pos] == ' ') pos++;
    auto start = pos;
    while (pos < command.size() && command[pos] != ' ') pos++;
    return command.substr(start, pos - start);
}

bool Command::hasmore() {
    return command.find_first_not_of(' ', pos) != std::string::npos;
}