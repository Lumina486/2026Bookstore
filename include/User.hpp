#pragma once

#include "MemoryRiver.hpp"
#include <string>
#include <array>

class User {
private:
char password[31];
public:
    char user_id[31];
    bool is_login;
    int privilege;
    char username[31];
    User() = default;
    User(const std::string& _userID, const std::string& _password, const std::string& _username);
    bool checkPassword(const std::string& pw);
    void setPassword(const std::string& pw);
};