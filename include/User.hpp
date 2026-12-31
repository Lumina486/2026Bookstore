#pragma once

#include "MemoryRiver.hpp"
#include "Utility.hpp"
#include <string>
#include <array>

class User {
private:
    std::array<char, 31> password{};
public:
    int privilege = 1;
    std::array<char, 31> user_id{};
    std::array<char, 31> username{};
    User() = default;
    User(const std::string& _userID, const std::string& _password, const std::string& _username);
    bool checkPassword(const std::string& pw);
    void setPassword(const std::string& pw);
};