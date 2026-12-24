#pragma once

#include "Command.hpp"
#include "User.hpp"
#include "Multimap.hpp"
#include "Utility.hpp"
#include <vector>
#include <map>

class Bookstore {
private:
    Command command;
    std::map<std::string, int> login_count;
    std::vector<User> loginstack;
    MemoryRiver<User, 1> users;
    Multimap<std::array<char, 31>, int> users_pos;
public:
    Bookstore() = default;
    void run();
    void init();
    void Su();
    void Logout();
    void Register();
    void Passwd();
    void Useradd();
    void Delete();
    void Show();
    void Buy();
    void Report();
    void Select();                  
    void Modify();
    void Log();
};
