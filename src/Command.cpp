#include "Command.hpp"

bool Command::read() {
    std::getline(std::cin, command);
    pos = 0;
    return !command.empty();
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
