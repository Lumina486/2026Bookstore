#pragma once

#include "MemoryRiver.hpp"
#include <utility>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <array>

const int IDX_LEN = 65;
const int B = 200;

template<class K, class V>
struct Block {
    int size = 0;
    int next = -1;
    std::pair<K, V> items[B + 5];
    std::pair<K, V>& front();
    std::pair<K, V>& back();
};

inline bool file_exists(const std::string& name) {
    std::ifstream f(name, std::ios::binary);
    return f.good();
};

template<class K, class V>
class Multimap {
private:
    static constexpr int info_len = 1;
    const int sizeofT = sizeof(std::pair<K, V>);
    const std::string data_file;
    int head = -1;
    MemoryRiver<Block<K, V>, info_len> D;
    inline static int cnt = 0;
public:
    Multimap(const std::string& file_name = "Data" + std::to_string(cnt++));
    void insert(const K& key, const V& value);
    void erase(const K& key, const V& value);
    std::vector<std::pair<K, V>> find(const K& key);
    std::vector<std::pair<K, V>> traverse();
};