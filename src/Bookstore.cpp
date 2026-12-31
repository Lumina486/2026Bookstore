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
        trades.open();
        return;
    }
    trades.initialise(trades_file);
    books.initialise(books_file);
    users.initialise(users_file);
    trades.open();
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
    if (command.hasmore()) return command.invalid();
    auto isbn_arr = str2arr<21>(isbn);
    auto result = books_isbn.find(isbn_arr);
    if (!result.empty()) {
        loginstack.back().book_pos = result.front().second;
        return;
    }
    else {
        Book book(isbn);
        int pos = books.write(book);
        books_isbn.insert(isbn_arr, pos);
        loginstack.back().book_pos = pos;
    }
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

    while (command.hasmore()) {
        auto arg = command.get();
        auto eq_pos = arg.find('=');
        if (eq_pos == std::string::npos) return command.invalid();
        auto index = arg.substr(0, eq_pos), value = arg.substr(eq_pos + 1);
        if (value.empty() || index_set.count(index)) return command.invalid();
        index_set.insert(index);

        if (index == "-ISBN") {
            if (!isbn_check(value) || value == old_book.isbn || !books_isbn.find(str2arr<21>(value)).empty()) return command.invalid();
            new_book.set_isbn(value);
        }
        else if (index == "-price") {
            if (!price_get(value, new_book.price)) return command.invalid();
        }
        else if (index == "-name") {
            if (value.length() < 3 || value.front() != '"' || value.back() != '"') return command.invalid();
            value = value.substr(1, value.size() - 2);
            if (!charset2_check(value) || value.empty() || value.length() > 60) return command.invalid();
            new_book.set_name(value);
        }
        else if (index == "-author") {
            if (value.length() < 3 || value.front() != '"' || value.back() != '"') return command.invalid();
            value = value.substr(1, value.size() - 2);
            if (!charset2_check(value) || value.empty() || value.length() > 60) return command.invalid();
            new_book.set_author(value);
        }
        else if (index == "-keyword") {
            if (value.length() < 3 || value.front() != '"' || value.back() != '"') return command.invalid();
            value = value.substr(1, value.size() - 2);
            if (!charset2_check(value) || value.empty() || value.length() > 60) return command.invalid();
            if (!split_keywords(value, new_keys)) return command.invalid();
            new_book.set_keyword(value);
        }
        else return command.invalid();
    }

    replace_index(books_isbn, old_book.isbn, new_book.isbn, book_pos);
    replace_index(books_name, old_book.name, new_book.name, book_pos);
    replace_index(books_author, old_book.author, new_book.author, book_pos);

    if (index_set.count("-keyword")) {
        split_keywords(old_book.keyword, old_keys);
        for (const auto& key : old_keys)
            if (!new_keys.count(key)) books_keyword.erase(str2arr<61>(key), book_pos);
        for (const auto& key : new_keys)
            if (!old_keys.count(key)) books_keyword.insert(str2arr<61>(key), book_pos);
    }

    books.update(new_book, book_pos);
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
            return std::string(a.isbn) < std::string(b.isbn);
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

    record_trade(-cost);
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

    record_trade(total);
}

void Bookstore::record_trade(long long money) {
    int n = 0; trades.get_info(n, 1);
    Trade t;
    if (n > 0) trades.read(t, n - 1);
    if (money > 0) t.in += money;
    if (money < 0) t.out -= money;

    trades.write(t);
    trades.write_info(n + 1, 1);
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

    if (arg == "finance") {

    }
    else if(arg == "employee") {

    }
    else if (arg == "commodity") {

    }
    else {
        command.invalid();
    }
}