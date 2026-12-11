#include <fstream>
#include <iostream>
#include <string>
#include <cstring>
#include <fstream>
#include <vector>

using std::string;
using std::fstream;
using std::ifstream;
using std::ofstream;

template<class T, int info_len = 2>
class MemoryRiver {
private:
    fstream file;
    string file_name;
    int sizeofT = sizeof(T);
public:
    MemoryRiver() = default;

    MemoryRiver(const string& file_name) : file_name(file_name) {}

    void open() {
        file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
    }

    void initialise(string FN = "") {
        if (FN != "") file_name = FN;
        file.open(file_name, std::ios::out | std::ios::binary);
        int tmp = 0;
        for (int i = 0; i < info_len; ++i)
            file.write(reinterpret_cast<char*>(&tmp), sizeof(int));
        file.close();
    }

    void get_info(int& tmp, int n) {
        if (n > info_len) return;
        file.seekg((n - 1) * sizeof(int));
        file.read(reinterpret_cast<char*>(&tmp), sizeof(int));
    }

    void write_info(int tmp, int n) {
        if (n > info_len) return;
        file.seekp((n - 1) * sizeof(int));
        file.write(reinterpret_cast<char*>(&tmp), sizeof(int));
    }

    int write(T& t) {
        file.seekp(0, std::ios::end);
        int index = file.tellp();
        file.write(reinterpret_cast<char*>(&t), sizeof(T));
        return (index - info_len * sizeof(int)) / sizeof(T);
    }

    void update(T& t, const int index) {
        file.seekp(info_len * sizeof(int) + index * sizeof(T));
        file.write(reinterpret_cast<char*>(&t), sizeof(T));
    }

    void read(T& t, const int index) {
        file.seekg(info_len * sizeof(int) + index * sizeof(T));
        file.read(reinterpret_cast<char*>(&t), sizeof(T));
    }

    void Delete(int index) {
    }
};

const std::string DATA_FILE = "data";
const int IDX_LEN = 65;
const int B = 200;

struct Item {
    char index[IDX_LEN];
    int value;
    bool operator<(const Item& other) const {
        int cmp = strcmp(index, other.index);
        return cmp == 0 ? value < other.value : cmp < 0;
    }
    bool operator==(const Item& other) const {
        return strcmp(index, other.index) == 0 && value == other.value;
    }
    bool operator<=(const Item& other) const {
        return *this < other || *this == other;
    }
};

struct Block {
    int size = 0;
    int next = -1;
    Item items[B + 5];
    Item& front() { return items[0]; }
    Item& back() { return items[size - 1]; }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0), std::cout.tie(0);
    int head = -1;
    MemoryRiver<Block, 1> D(DATA_FILE);
    auto file_exists = [](const std::string& name) {
        std::ifstream f(name, std::ios::binary);
        return f.good();
        };
    bool exists = file_exists(DATA_FILE);
    if (!exists) D.initialise();
    D.open();
    if (exists) D.get_info(head, 1);
    else D.write_info(head, 1);
    int n; std::cin >> n;
    while (n--) {
        char op[10];
        std::cin >> op;
        if (strcmp(op, "insert") == 0) {
            Item item; std::cin >> item.index >> item.value;
            if (head == -1) {
                Block tmp; tmp.items[0] = item; tmp.size = 1;
                head = D.write(tmp);
                D.write_info(head, 1);
            }
            else {
                int prev = -1, i = head; Block tmp;
                while (i != -1) {
                    D.read(tmp, i);
                    if (item < tmp.front()) break;
                    prev = i, i = tmp.next;
                }
                if (i == head) {
                    if (tmp.size < B) {
                        for (int j = tmp.size; j > 0; j--)
                            tmp.items[j] = tmp.items[j - 1];
                        tmp.items[0] = item;
                        tmp.size++;
                        D.update(tmp, head);
                    }
                    else {
                        Block new_block; new_block.items[0] = item; new_block.size = 1;
                        new_block.next = head;
                        head = D.write(new_block);
                        D.write_info(head, 1);
                    }
                }
                else {
                    D.read(tmp, prev);
                    int j = tmp.size;
                    while (j > 0 && item < tmp.items[j - 1]) {
                        tmp.items[j] = tmp.items[j - 1];
                        j--;
                    }
                    tmp.items[j] = item;
                    tmp.size++;
                    if (tmp.size > B) {
                        Block next_block;
                        if (i != -1) {
                            D.read(next_block, i);
                            if (next_block.size < B) {
                                for (int j = next_block.size; j > 0; j--)
                                    next_block.items[j] = next_block.items[j - 1];
                                next_block.items[0] = tmp.back();
                                next_block.size++;
                                tmp.size--;
                                D.update(next_block, i);
                                D.update(tmp, prev);
                                continue;
                            }
                        }
                        next_block.items[0] = tmp.back(); next_block.size = 1;
                        next_block.next = tmp.next;
                        tmp.size--;
                        tmp.next = D.write(next_block);
                        D.update(tmp, prev);
                    }
                    else D.update(tmp, prev);
                }
            }
        }
        else if (strcmp(op, "delete") == 0) {
            Item item; std::cin >> item.index >> item.value;
            if (head != -1) {
                int prev = -1, i = head; Block tmp;
                while (i != -1) {
                    D.read(tmp, i);
                    if (tmp.front() <= item && item <= tmp.back()) break;
                    prev = i, i = tmp.next;
                }
                if (i != -1) {
                    for (int j = 0; j < tmp.size; j++) {
                        if (tmp.items[j] == item) {
                            for (int k = j; k < tmp.size - 1; k++)
                                tmp.items[k] = tmp.items[k + 1];
                            tmp.size--;
                            break;
                        }
                    }
                    if (tmp.size == 0) {
                        if (i == head) {
                            head = tmp.next;
                            D.write_info(head, 1);
                        }
                        else {
                            int next = tmp.next;
                            D.read(tmp, prev);
                            tmp.next = next;
                            D.update(tmp, prev);
                        }
                    }
                    else D.update(tmp, i);
                }
            }
        }
        else if (strcmp(op, "find") == 0) {
            Item item; std::cin >> item.index;
            std::vector<int> res;
            if (head != -1) {
                int i = head; Block tmp;
                while (i != -1) {
                    D.read(tmp, i);
                    if (strcmp(tmp.front().index, item.index) > 0) break;
                    bool found = 1;
                    item.value = -2147483648;
                    found &= item <= tmp.back();
                    item.value = 2147483647;
                    found &= tmp.front() <= item;
                    if (found) {
                        for (int j = 0; j < tmp.size; j++)
                            if (strcmp(tmp.items[j].index, item.index) == 0)
                                res.push_back(tmp.items[j].value);
                    }
                    i = tmp.next;
                }
            }
            if (res.empty()) std::cout << "null" << std::endl;
            else {
                for (int j = 0; j < res.size(); j++) {
                    if (j > 0) std::cout << " ";
                    std::cout << res[j];
                }
                std::cout << std::endl;
            }
        }
    }
    return 0;
}