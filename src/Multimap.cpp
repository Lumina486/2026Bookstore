#include "Multimap.hpp"

template<class K, class V>
std::pair<K, V>& Block<K, V>::front() {
    return items[0];
}

template<class K, class V>
std::pair<K, V>& Block<K, V>::back() {
    return items[size - 1];
}

template<class K, class V>
Multimap<K, V>::Multimap(const std::string& file_name) : D(file_name) {
    bool exists = file_exists(file_name);
    if (!exists) D.initialise(file_name);
    D.open();
    if (exists) D.get_info(head, 1);
    else D.write_info(head, 1);
}

template<class K, class V>
void Multimap<K, V>::insert(const K& key, const V& value) {
    std::pair<K, V> item(key, value);
    if (head == -1) {
        Block<K, V> tmp; tmp.items[0] = item; tmp.size = 1;
        head = D.write(tmp);
        D.write_info(head, 1);
    }
    else {
        int prev = -1, i = head; Block<K, V> tmp;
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
                Block<K, V> new_block; new_block.items[0] = item; new_block.size = 1;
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
                Block<K, V> next_block;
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
                        return;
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

template<class K, class V>
void Multimap<K, V>::erase(const K& key, const V& value) {
    std::pair<K, V> item(key, value);
    if (head != -1) {
        int prev = -1, i = head; Block<K, V> tmp;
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

template<class K, class V>
std::vector<std::pair<K, V>> Multimap<K, V>::find(const K& key) {
    std::vector<std::pair<K, V>> result;
    Block<K, V> block;
    for (int id = head; id != -1; id = block.next) {
        D.read(block, id);
        if (block.back().first < key) continue;
        for (int j = 0; j < block.size; j++) {
            const auto& entry = block.items[j];
            if (entry.first < key) continue;
            if (key < entry.first) return result;
            result.push_back(entry);
        }
    }
    return result;
}

template<class K, class V>
std::vector<std::pair<K, V>> Multimap<K, V>::traverse() {
    std::vector<std::pair<K, V>> result;
    Block<K, V> block;
    for(int id = head; id != -1; id = block.next) {
        D.read(block, id);
        for(int i = 0; i < block.size; ++i)
            result.push_back(block.items[i]);
    }
    return result;
}

template struct Block<std::array<char, 31>, int>;
template class Multimap<std::array<char, 31>, int>;

template struct Block<std::array<char, 21>, int>;
template class Multimap<std::array<char, 21>, int>;

template struct Block<std::array<char, 61>, int>;
template class Multimap<std::array<char, 61>, int>;