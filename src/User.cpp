#include "User.hpp"

#include <cstring>

User::User(const std::string& _userID, const std::string& _password, const std::string& _username) : privilege(1) {
    std::memcpy(user_id, _userID.data(), _userID.size()); user_id[_userID.size()] = '\0';
    std::memcpy(password, _password.data(), _password.size()); password[_password.size()] = '\0';
    std::memcpy(username, _username.data(), _username.size()); username[_username.size()] = '\0';
}

bool User::checkPassword(const std::string& pw) {
    return pw == password;
}

void User::setPassword(const std::string& pw) {
    std::memcpy(password, pw.data(), pw.size()); password[pw.size()] = '\0';
}