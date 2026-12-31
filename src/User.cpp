#include "User.hpp"

#include <cstring>

User::User(const std::string& _userID, const std::string& _password, const std::string& _username)
    : password(str2arr<31>(_password)), user_id(str2arr<31>(_userID)), username(str2arr<31>(_username)) {}

bool User::checkPassword(const std::string& pw) {
    return pw == password.data();
}

void User::setPassword(const std::string& pw) {
    password = str2arr<31>(pw);
}