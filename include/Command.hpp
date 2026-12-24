#pragma once

#include <string>
#include <iostream>

class Command {
private:
    std::size_t pos;
    std::string command;
public:
    Command() = default;
    bool read();
    void invalid();
    std::string get();
    bool hasmore();
};