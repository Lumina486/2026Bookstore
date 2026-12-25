#include "Bookstore.hpp"

void Bookstore::run() {
    while (command.read()) {
        std::string cmd = command.get();
        if (cmd == "exit" || cmd == "quit") {
            if (command.hasmore()) command.invalid();
            else break;
        }
        else if (cmd == "su") Su();
        else if (cmd == "logout") Logout();
        else if (cmd == "register") Register();
        else if (cmd == "passwd") Passwd();
        else if (cmd == "useradd") Useradd();
        else if (cmd == "delete") Delete();
        // else if (cmd == "show") Show();
        // else if (cmd == "buy") Buy();
        // else if (cmd == "report") Report();
        else if (cmd == "select") Select();
        // else if (cmd == "modify") Modify();
        // else if (cmd == "log") Log();
        else command.invalid();
    }
}

void Bookstore::Su() {
    auto user_id = command.get(); if (user_id.empty() || user_id.length() > 30 || !charset1_check(user_id)) return command.invalid();
    std::array<char, 31> user_id_array{}; std::copy(user_id.begin(), user_id.end(), user_id_array.begin());
    auto pos = users_pos.find(user_id_array); if (pos.empty()) return command.invalid();
    User user; users.read(user, pos[0].second);
    auto password = command.get(); if (password.length() > 30 || !charset1_check(password)) return command.invalid();
    if (command.hasmore()) return command.invalid();
    if (password.empty()) {
        if (!loginstack.empty() && loginstack.back().privilege > user.privilege) {
            loginstack.push_back({ user_id, user.privilege });
            login_count[user_id]++;
        }
        else {
            command.invalid();
        }
    }
    else {
        if (user.checkPassword(password)) {
            loginstack.push_back({ user_id, user.privilege });
            login_count[user_id]++;
        }
        else {
            command.invalid();
        }
    }
}

void Bookstore::Logout() {
    if (command.hasmore()) return command.invalid();
    if (loginstack.empty()) {
        command.invalid();
    }
    else {
        std::string user_id(loginstack.back().user_id);
        if (!--login_count[user_id]) {
            login_count.erase(user_id);
        }
        loginstack.pop_back();
    }
}

void Bookstore::Register() {
    auto user_id = command.get(); if (user_id.empty() || user_id.length() > 30 || !charset1_check(user_id)) return command.invalid();
    auto password = command.get(); if (password.empty() || password.length() > 30 || !charset1_check(password)) return command.invalid();
    auto username = command.get(); if (username.empty() || username.length() > 30 || !charset3_check(username)) return command.invalid();
    if (command.hasmore()) return command.invalid();
    std::array<char, 31> user_id_array{}; std::copy(user_id.begin(), user_id.end(), user_id_array.begin());
    if (!users_pos.find(user_id_array).empty()) return command.invalid();
    User new_user(user_id, password, username);
    auto pos = users.write(new_user);
    users_pos.insert(user_id_array, pos);
}

void Bookstore::Passwd() {
    if (loginstack.empty()) return command.invalid();
    auto user_id = command.get(); if (user_id.empty() || user_id.length() > 30 || !charset1_check(user_id)) return command.invalid();
    std::array<char, 31> user_id_array{}; std::copy(user_id.begin(), user_id.end(), user_id_array.begin());
    auto pos = users_pos.find(user_id_array); if (pos.empty()) return command.invalid();
    User user; users.read(user, pos[0].second);
    auto old_password = command.get(); if (old_password.empty() || old_password.length() > 30 || !charset1_check(old_password)) return command.invalid();
    auto new_password = command.get(); if (new_password.length() > 30 || !charset1_check(new_password)) return command.invalid();
    if (command.hasmore()) return command.invalid();
    if (new_password.empty()) {
        if (loginstack.back().privilege == 7) {
            std::swap(old_password, new_password);
            user.setPassword(new_password);
            users.update(user, pos[0].second);
        }
        else {
            command.invalid();
        }
    }
    else {
        if (user.checkPassword(old_password)) {
            user.setPassword(new_password);
            users.update(user, pos[0].second);
        }
        else {
            command.invalid();
        }
    }
}

void Bookstore::Useradd() {
    if (loginstack.empty() || loginstack.back().privilege < 3) return command.invalid();
    auto user_id = command.get(); if (user_id.empty() || user_id.length() > 30 || !charset1_check(user_id)) return command.invalid();
    auto password = command.get(); if (password.empty() || password.length() > 30 || !charset1_check(password)) return command.invalid();
    auto privilege_str = command.get(); if (privilege_str.length() != 1 || !isdigit(privilege_str[0])) return command.invalid();
    int privilege = privilege_str[0] - '0'; if (privilege >= loginstack.back().privilege || (privilege != 1 && privilege != 3)) return command.invalid();
    auto username = command.get(); if (username.empty() || username.length() > 30 || !charset3_check(username)) return command.invalid();
    if (command.hasmore()) return command.invalid();
    std::array<char, 31> user_id_array{}; std::copy(user_id.begin(), user_id.end(), user_id_array.begin());
    if (!users_pos.find(user_id_array).empty()) return command.invalid();
    User new_user(user_id, password, username); new_user.privilege = privilege;
    auto pos = users.write(new_user);
    users_pos.insert(user_id_array, pos);
}

void Bookstore::Delete() {
    if (loginstack.empty() || loginstack.back().privilege < 7) return command.invalid();
    auto user_id = command.get(); if (user_id.empty() || user_id.length() > 30 || !charset1_check(user_id)) return command.invalid();
    if (command.hasmore()) return command.invalid();
    std::array<char, 31> user_id_array{}; std::copy(user_id.begin(), user_id.end(), user_id_array.begin());
    if (login_count.count(user_id)) return command.invalid();
    auto pos = users_pos.find(user_id_array); if (pos.empty()) return command.invalid();
    User user; users.read(user, pos[0].second);
    // users.erase(pos[0].second);
    users_pos.erase(user_id_array, pos[0].second);
}

void Bookstore::init() {
    auto file_exists = [](const std::string& name) {
        std::ifstream f(name, std::ios::binary);
        return f.good();
        };
    if (file_exists(users_file)) {
        users.open();
        books.open();
        return;
    }
    books.initialise(books_file);
    users.initialise(users_file);
    books.open();
    users.open();
    User root("root", "sjtu", "root");
    root.privilege = 7, root.is_login = false;
    int pos = users.write(root);
    std::array<char, 31> key{ "root" };
    users_pos.insert(key, pos);
}

void Bookstore::Select() {
    if (loginstack.empty() || loginstack.back().privilege < 3) return command.invalid();
    auto isbn = command.get(); if (isbn.empty() || !isbn_check(isbn)) return command.invalid();
    if(command.hasmore()) return command.invalid();
    std::array<char, 21> key; std::copy(isbn.begin(), isbn.end(), key.begin());
    auto result = books_isbn.find(key);
    if (!result.empty()) {
        loginstack.back().book_pos = result.front().second;
        return;
    }
    else {
        Book book(isbn);
        int pos = books.write(book);
        books_isbn.insert(key, pos);
        loginstack.back().book_pos = pos;
    }
}