#pragma once

#include "Command.hpp"
#include "User.hpp"
#include "Multimap.hpp"
#include "Utility.hpp"
#include "Book.hpp"
#include "Log.hpp"
#include <vector>
#include <iomanip>
#include <map>
#include <iostream>

const std::string users_file = "users.dat";
const std::string users_pos_file = "users_pos.dat";
const std::string books_file = "books.dat";
const std::string books_isbn_file = "books_isbn.dat";
const std::string books_name_file = "books_name.dat";
const std::string books_author_file = "books_author.dat";
const std::string books_keyword_file = "books_keyword.dat";
const std::string trades_file = "trades.dat";
const std::string logs_file = "logs.dat";
class Bookstore {
private:
    Command command;
    std::map<std::string, int> login_count;

    struct LoginFrame {
        std::string user_id;
        int privilege;
        int book_pos = -1;
    };
    std::vector<LoginFrame> loginstack;
    MemoryRiver<User, 1> users{ users_file };
    Multimap<std::array<char, 31>, int> users_pos{ users_pos_file };

    MemoryRiver<Book, 1> books{ books_file };

    Multimap<std::array<char, 21>, int> books_isbn{ books_isbn_file };
    Multimap<std::array<char, 61>, int> books_name{ books_name_file };
    Multimap<std::array<char, 61>, int> books_author{ books_author_file };
    Multimap<std::array<char, 61>, int> books_keyword{ books_keyword_file };
    MemoryRiver<Trade, 1> trades{ trades_file };
    MemoryRiver<Log_Record, 1> logs{ logs_file };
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
    void Show_Finance();
    void Select();
    void Modify();
    void Import();
    void Report();
    void Log();
    void Report_Employee();
    void Report_Finance();
    void record_trade(const std::string& isbn, long long quantity, long long money);
    void record_log(const std::string& action, const std::string& target = "", const std::string& detail = "", long long quantity = 0, long long money = 0);
    void print_logs(bool employee_only = false);
};