#pragma once

#include "Command.hpp"
#include "User.hpp"
#include "Multimap.hpp"
#include "Utility.hpp"
#include <vector>
#include <map>
const std::string users_file = "users.dat";
const std::string users_pos_file = "users_pos.dat";

class Bookstore {
private:
    Command command;
    std::map<std::string, int> login_count;
    std::vector<User> loginstack;
    MemoryRiver<User, 1> users{users_file};
    Multimap<std::array<char, 31>, int> users_pos{users_pos_file};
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
