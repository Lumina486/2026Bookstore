#include "Command.hpp"

bool Command::read() {
    while (std::getline(std::cin, command)) {
        pos = 0;
        if (command.find_first_not_of(' ') != std::string::npos)
            return true;
    }
    return false;
}

void Command::invalid() {
    std::cout << "Invalid" << std::endl;
}

std::string Command::get() {
    std::string token;
    while (pos < command.size() && isspace(command[pos])) pos++;
    while (pos < command.size() && !isspace(command[pos])) token += command[pos++];
    return token;
}

bool Command::hasmore() {
    return command.find_first_not_of(' ', pos)
           != std::string::npos;
}