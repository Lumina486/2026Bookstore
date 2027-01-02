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
        else if (cmd == "show") Show();
        else if (cmd == "buy") Buy();
        else if (cmd == "report") Report();
        else if (cmd == "select") Select();
        else if (cmd == "modify") Modify();
        else if (cmd == "import") Import();
        else if (cmd == "log") Log();
        else command.invalid();
    }
}

void Bookstore::Su() {
    auto user_id = command.get(); if (user_id.empty() || user_id.length() > 30 || !charset1_check(user_id)) return command.invalid();
    auto user_id_array = str2arr<31>(user_id);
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
            return command.invalid();
        }
    }
    else {
        if (user.checkPassword(password)) {
            loginstack.push_back({ user_id, user.privilege });
            login_count[user_id]++;
        }
        else {
            return command.invalid();
        }
    }
    record_log("su", user_id);
}

void Bookstore::Logout() {
    if (command.hasmore()) return command.invalid();
    if (loginstack.empty()) {
        return command.invalid();
    }
    else {
        std::string user_id(loginstack.back().user_id);
        if (!--login_count[user_id]) {
            login_count.erase(user_id);
        }
        record_log("logout", user_id);
        loginstack.pop_back();
    }
}

void Bookstore::Register() {
    auto user_id = command.get(); if (user_id.empty() || user_id.length() > 30 || !charset1_check(user_id)) return command.invalid();
    auto password = command.get(); if (password.empty() || password.length() > 30 || !charset1_check(password)) return command.invalid();
    auto username = command.get(); if (username.empty() || username.length() > 30 || !charset3_check(username)) return command.invalid();
    if (command.hasmore()) return command.invalid();
    auto user_id_array = str2arr<31>(user_id);
    if (!users_pos.find(user_id_array).empty()) return command.invalid();
    User new_user(user_id, password, username);
    auto pos = users.write(new_user);
    users_pos.insert(user_id_array, pos);
    record_log("register", user_id, username);
}

void Bookstore::Passwd() {
    if (loginstack.empty()) return command.invalid();
    auto user_id = command.get(); if (user_id.empty() || user_id.length() > 30 || !charset1_check(user_id)) return command.invalid();
    auto user_id_array = str2arr<31>(user_id);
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
            return command.invalid();
        }
    }
    else {
        if (user.checkPassword(old_password)) {
            user.setPassword(new_password);
            users.update(user, pos[0].second);
        }
        else {
            return command.invalid();
        }
    }
    record_log("passwd", user_id);
}

void Bookstore::Useradd() {
    if (loginstack.empty() || loginstack.back().privilege < 3) return command.invalid();
    auto user_id = command.get(); if (user_id.empty() || user_id.length() > 30 || !charset1_check(user_id)) return command.invalid();
    auto password = command.get(); if (password.empty() || password.length() > 30 || !charset1_check(password)) return command.invalid();
    auto privilege_str = command.get(); if (privilege_str.length() != 1 || !isdigit(privilege_str[0])) return command.invalid();
    int privilege = privilege_str[0] - '0'; if (privilege >= loginstack.back().privilege || (privilege != 1 && privilege != 3)) return command.invalid();
    auto username = command.get(); if (username.empty() || username.length() > 30 || !charset3_check(username)) return command.invalid();
    if (command.hasmore()) return command.invalid();
    auto user_id_array = str2arr<31>(user_id);
    if (!users_pos.find(user_id_array).empty()) return command.invalid();
    User new_user(user_id, password, username); new_user.privilege = privilege;
    auto pos = users.write(new_user);
    users_pos.insert(user_id_array, pos);
    record_log("useradd", user_id, "Username=" + username + " Privilege=" + std::to_string(privilege));
}

void Bookstore::Delete() {
    if (loginstack.empty() || loginstack.back().privilege < 7) return command.invalid();
    auto user_id = command.get(); if (user_id.empty() || user_id.length() > 30 || !charset1_check(user_id)) return command.invalid();
    if (command.hasmore()) return command.invalid();
    auto user_id_array = str2arr<31>(user_id);
    if (login_count.count(user_id)) return command.invalid();
    auto pos = users_pos.find(user_id_array); if (pos.empty()) return command.invalid();
    User user; users.read(user, pos[0].second);
    // users.erase(pos[0].second);
    users_pos.erase(user_id_array, pos[0].second);
    record_log("delete", user_id);
}

void Bookstore::init() {
    auto file_exists = [](const std::string& name) {
        std::ifstream f(name, std::ios::binary);
        return f.good();
        };

    if (file_exists(users_file)) {
        if (!file_exists(logs_file)) logs.initialise(logs_file);
        logs.open();
        users.open();
        books.open();
        trades.open();
        return;
    }
    logs.initialise(logs_file);
    trades.initialise(trades_file);
    books.initialise(books_file);
    users.initialise(users_file);
    logs.open();
    trades.open();
    books.open();
    users.open();
    User root("root", "sjtu", "root");
    root.privilege = 7;
    int pos = users.write(root);
    std::array<char, 31> key{ "root" };
    users_pos.insert(key, pos);
}

void Bookstore::Select() {
    if (loginstack.empty() || loginstack.back().privilege < 3) return command.invalid();
    auto isbn = command.get(); if (isbn.empty() || !isbn_check(isbn)) return command.invalid();
    if (command.hasmore()) return command.invalid();
    auto isbn_arr = str2arr<21>(isbn);
    auto result = books_isbn.find(isbn_arr);
    if (!result.empty()) {
        loginstack.back().book_pos = result.front().second;
    }
    else {
        Book book(isbn);
        int pos = books.write(book);
        books_isbn.insert(isbn_arr, pos);
        loginstack.back().book_pos = pos;
    }
    record_log("select", isbn);
}

template<std::size_t N>
void replace_index(Multimap<std::array<char, N>, int>& D, const std::string& _old, const std::string& _new, int pos) {
    if (_old == _new) return;
    if (!_old.empty()) D.erase(str2arr<N>(_old), pos);
    if (!_new.empty()) D.insert(str2arr<N>(_new), pos);
}

void Bookstore::Modify() {
    if (loginstack.empty() || loginstack.back().privilege < 3) return command.invalid();
    int book_pos = loginstack.back().book_pos;
    if (book_pos == -1 || !command.hasmore()) return command.invalid();
    Book old_book;
    books.read(old_book, book_pos);
    Book new_book = old_book;
    std::set<std::string> index_set;
    std::set<std::string> old_keys, new_keys;
    std::string detail;

    while (command.hasmore()) {
        auto arg = command.get();
        if (!detail.empty()) detail += " ";
        detail += arg;
        auto eq_pos = arg.find('=');
        if (eq_pos == std::string::npos) return command.invalid();
        auto index = arg.substr(0, eq_pos), value = arg.substr(eq_pos + 1);
        if (value.empty() || index_set.count(index)) return command.invalid();
        index_set.insert(index);

        if (index == "-ISBN") {
            if (!isbn_check(value) || value == old_book.isbn.data() || !books_isbn.find(str2arr<21>(value)).empty()) return command.invalid();
            new_book.isbn = str2arr<21>(value);
        }
        else if (index == "-price") {
            if (!price_get(value, new_book.price)) return command.invalid();
        }
        else if (index == "-name") {
            if (value.length() < 3 || value.front() != '"' || value.back() != '"') return command.invalid();
            value = value.substr(1, value.size() - 2);
            if (!charset2_check(value) || value.empty() || value.length() > 60) return command.invalid();
            new_book.name = str2arr<61>(value);
        }
        else if (index == "-author") {
            if (value.length() < 3 || value.front() != '"' || value.back() != '"') return command.invalid();
            value = value.substr(1, value.size() - 2);
            if (!charset2_check(value) || value.empty() || value.length() > 60) return command.invalid();
            new_book.author = str2arr<61>(value);
        }
        else if (index == "-keyword") {
            if (value.length() < 3 || value.front() != '"' || value.back() != '"') return command.invalid();
            value = value.substr(1, value.size() - 2);
            if (!charset2_check(value) || value.empty() || value.length() > 60) return command.invalid();
            if (!split_keywords(value, new_keys)) return command.invalid();
            new_book.keyword = str2arr<61>(value);
        }
        else return command.invalid();
    }

    replace_index(books_isbn, old_book.isbn.data(), new_book.isbn.data(), book_pos);
    replace_index(books_name, old_book.name.data(), new_book.name.data(), book_pos);
    replace_index(books_author, old_book.author.data(), new_book.author.data(), book_pos);

    if (index_set.count("-keyword")) {
        split_keywords(old_book.keyword.data(), old_keys);
        for (const auto& key : old_keys)
            if (!new_keys.count(key)) books_keyword.erase(str2arr<61>(key), book_pos);
        for (const auto& key : new_keys)
            if (!old_keys.count(key)) books_keyword.insert(str2arr<61>(key), book_pos);
    }

    books.update(new_book, book_pos);
    record_log("modify", old_book.isbn.data(), detail);
}

void Bookstore::Show() {
    if (loginstack.empty() || loginstack.back().privilege < 1) return command.invalid();
    if (!command.hasmore()) {
        auto result = books_isbn.traverse();
        for (const auto& p : result) {
            Book book;
            books.read(book, p.second);
            book.print();
        }
        if (result.empty()) std::cout << std::endl;
    }
    else {
        auto arg = command.get();
        if (arg == "finance") {
            Show_Finance();
            return;
        }
        if (command.hasmore()) return command.invalid();
        auto eq_pos = arg.find('=');
        if (eq_pos == std::string::npos) return command.invalid();
        auto index = arg.substr(0, eq_pos), value = arg.substr(eq_pos + 1);
        if (value.empty()) return command.invalid();
        std::vector<int> result;
        if (index == "-ISBN") {
            if (!isbn_check(value)) return command.invalid();
            auto isbn_arr = str2arr<21>(value);
            auto bool_pos = books_isbn.find(isbn_arr);
            for (const auto& p : bool_pos) result.push_back(p.second);
        }
        else if (index == "-name") {
            if (value.length() < 3 || value.front() != '"' || value.back() != '"') return command.invalid();
            value = value.substr(1, value.size() - 2);
            if (value.length() > 60 || !charset2_check(value)) return command.invalid();
            auto name_arr = str2arr<61>(value);
            auto bool_pos = books_name.find(name_arr);
            for (const auto& p : bool_pos) result.push_back(p.second);
        }
        else if (index == "-author") {
            if (value.length() < 3 || value.front() != '"' || value.back() != '"') return command.invalid();
            value = value.substr(1, value.size() - 2);
            if (value.length() > 60 || !charset2_check(value)) return command.invalid();
            auto author_arr = str2arr<61>(value);
            auto bool_pos = books_author.find(author_arr);
            for (const auto& p : bool_pos) result.push_back(p.second);
        }
        else if (index == "-keyword") {
            if (value.length() < 3 || value.front() != '"' || value.back() != '"') return command.invalid();
            value = value.substr(1, value.size() - 2);
            if (value.find('|') != std::string::npos) return command.invalid();
            if (value.length() > 60 || !charset2_check(value)) return command.invalid();
            auto keyword_arr = str2arr<61>(value);
            auto bool_pos = books_keyword.find(keyword_arr);
            for (const auto& p : bool_pos) result.push_back(p.second);
        }
        else return command.invalid();
        std::vector<Book> show_books;
        for (const auto& pos : result) {
            Book book;
            books.read(book, pos);
            show_books.push_back(book);
        }
        std::sort(show_books.begin(), show_books.end(), [](const Book& a, const Book& b) {
            return a.isbn < b.isbn;
            });
        for (const auto& book : show_books)
            book.print();
        if (result.empty()) std::cout << std::endl;
    }
}

void Bookstore::Import() {
    if (loginstack.empty() || loginstack.back().privilege < 3) return command.invalid();
    int pos = loginstack.back().book_pos;
    if (pos == -1) return command.invalid();
    long long quantity = 0, cost = 0;
    if (!quantity_get(command.get(), quantity) || quantity <= 0) return command.invalid();
    if (!price_get(command.get(), cost) || cost <= 0) return command.invalid();
    if (command.hasmore()) return command.invalid();
    Book book;
    books.read(book, pos);
    book.quantity += quantity;
    books.update(book, pos);

    record_trade(book.isbn.data(), -quantity, -cost);
}

void Bookstore::Buy() {
    if (loginstack.empty() || loginstack.back().privilege < 1) return command.invalid();
    auto isbn = command.get(); if (isbn.empty() || !isbn_check(isbn)) return command.invalid();
    long long quantity; if (!quantity_get(command.get(), quantity) || quantity <= 0) return command.invalid();
    if (command.hasmore()) return command.invalid();
    auto result = books_isbn.find(str2arr<21>(isbn));
    if (result.empty()) return command.invalid();
    int pos = result.front().second;
    Book book; books.read(book, pos);
    if (quantity > book.quantity) return command.invalid();

    book.quantity -= quantity;
    books.update(book, pos);
    long long total = book.price * quantity;
    std::cout << total / 100 << '.' << std::setw(2) << std::setfill('0') << total % 100 << std::endl;

    record_trade(isbn, quantity, total);
}

void Bookstore::record_trade(const std::string& isbn, long long quantity, long long money) {
    int n = 0;
    trades.get_info(n, 1);
    Trade t;
    if (n > 0) trades.read(t, n - 1);
    if (money > 0) t.in += money;
    if (money < 0) t.out -= money;
    trades.write(t);
    trades.write_info(n + 1, 1);
    record_log(quantity < 0 ? "import" : "buy", isbn, "", quantity, money);
}

void Bookstore::Show_Finance() {
    if (loginstack.empty() || loginstack.back().privilege < 7) return command.invalid();
    int n = 0; trades.get_info(n, 1);
    long long cnt = n;
    if (command.hasmore()) {
        if (!quantity_get(command.get(), cnt) || command.hasmore() || cnt > n) return command.invalid();
        if (cnt == 0) {
            std::cout << '\n';
            return;
        }
    }

    Trade t{}, end{};
    if (cnt < n) trades.read(t, n - cnt - 1);
    if (n > 0) trades.read(end, n - 1);
    t.in = end.in - t.in;
    t.out = end.out - t.out;

    std::cout << "+ " << t.in / 100 << '.' << std::setw(2) << std::setfill('0') << t.in % 100
        << " - " << t.out / 100 << '.' << std::setw(2) << std::setfill('0') << t.out % 100 << std::endl;
}

void Bookstore::Report() {
    if (loginstack.empty() || loginstack.back().privilege < 7) return command.invalid();
    if (!command.hasmore()) return command.invalid();
    auto arg = command.get();
    if (command.hasmore()) return command.invalid();

    if (arg == "finance") Report_Finance();
    else if (arg == "employee") Report_Employee();
    else return command.invalid();
}

void Bookstore::Report_Employee() {
    print_logs(true);
}

void Bookstore::Log() {
    if (loginstack.empty() || loginstack.back().privilege < 7) return command.invalid();
    print_logs();
}

void Bookstore::record_log(const std::string& action, const std::string& target, const std::string& detail, long long quantity, long long money) {
    Log_Record t{};
    if (!loginstack.empty()) {
        const auto& user = loginstack.back();
        t.user_id = str2arr<31>(user.user_id);
        t.privilege = user.privilege;
    }
    t.action = str2arr<16>(action);
    t.target = str2arr<31>(target);
    t.detail = str2arr<301>(detail);
    t.quantity = quantity;
    t.money = money;

    int pos = logs.write(t);
    logs.write_info(pos + 1, 1);
}

void Bookstore::Report_Finance() {
    int n = 0, id = 0;
    logs.get_info(n, 1);

    std::cout << "| ID | UserID | Type | ISBN | Quantity | Amount |\n"
        << "| ---: | --- | --- | --- | ---: | ---: |\n";
    for (int i = 0; i < n; ++i) {
        Log_Record r{};
        logs.read(r, i);
        std::string action = r.action.data();
        if (action != "buy" && action != "import") continue;

        std::cout << "| " << ++id
            << " | " << r.user_id.data() 
            << " | " << action
            << " | " << r.target.data() 
            << " | " << std::abs(r.quantity)
            << " | " << (r.money < 0 ? "-" : "") << std::abs(r.money / 100) << '.' << std::setw(2) << std::setfill('0') << std::abs(r.money % 100)
            << " |\n";
    }
}

void Bookstore::print_logs(bool employee_only) {
    int n = 0, id = 0;
    logs.get_info(n, 1);

    std::cout << "| ID | UserID | Privilege | Action | Target | Detail | Quantity | Amount |\n"
              << "| ---: | --- | ---: | --- | --- | --- | ---: | ---: |\n";
    for (int i = 0; i < n; ++i) {
        Log_Record r{};
        logs.read(r, i);
        if (employee_only && r.privilege != 3) continue;

        std::string action = r.action.data();
        std::cout << "| " << ++id
                  << " | " << (r.user_id[0] ? r.user_id.data() : "Guest")
                  << " | " << r.privilege
                  << " | " << action
                  << " | " << r.target.data()
                  << " | " << r.detail.data();
        if (action == "buy" || action == "import") {
            std::cout << " | " << std::abs(r.quantity)
                      << " | " << (r.money < 0 ? "-" : "") << std::abs(r.money / 100) << '.' << std::setw(2) << std::setfill('0') << std::abs(r.money % 100)
                      << " |\n";
        }
        else {
            std::cout << " | - | - |\n";
        }
    }
}