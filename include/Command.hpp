#pragma once

#include <string>
#include <iostream>

class Command {
private:
    int pos;
    std::string command;
public:
    Command() = default;
    bool read();  
    void invalid();
    std::string get();
};