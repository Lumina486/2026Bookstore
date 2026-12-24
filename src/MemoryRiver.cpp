#include "MemoryRiver.hpp"

template<class T, int info_len>
void MemoryRiver<T, info_len>::open() {
    file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
}

template<class T, int info_len>
void MemoryRiver<T, info_len>::initialise(string FN = "") {
    if (FN != "") file_name = FN;
    file.open(file_name, std::ios::out | std::ios::binary);
    int tmp = 0;
    for (int i = 0; i < info_len; ++i)
        file.write(reinterpret_cast<char*>(&tmp), sizeof(int));
    file.close();
}

template<class T, int info_len>
void MemoryRiver<T, info_len>::get_info(int& tmp, int n) {
    if (n > info_len) return;
    file.seekg((n - 1) * sizeof(int));
    file.read(reinterpret_cast<char*>(&tmp), sizeof(int));
}

template<class T, int info_len>
void MemoryRiver<T, info_len>::write_info(int tmp, int n) {
    if (n > info_len) return;
    file.seekp((n - 1) * sizeof(int));
    file.write(reinterpret_cast<char*>(&tmp), sizeof(int));
}

template<class T, int info_len>
int MemoryRiver<T, info_len>::write(T& t) {
    file.seekp(0, std::ios::end);
    int index = file.tellp();
    file.write(reinterpret_cast<char*>(&t), sizeof(T));
    return (index - info_len * sizeof(int)) / sizeof(T);
}

template<class T, int info_len>
void MemoryRiver<T, info_len>::update(T& t, const int index) {
    file.seekp(info_len * sizeof(int) + index * sizeof(T));
    file.write(reinterpret_cast<char*>(&t), sizeof(T));
}

template<class T, int info_len>
void MemoryRiver<T, info_len>::read(T& t, const int index) {
    file.seekg(info_len * sizeof(int) + index * sizeof(T));
    file.read(reinterpret_cast<char*>(&t), sizeof(T));
}

template<class T, int info_len>
void MemoryRiver<T, info_len>::get_info(int& tmp, int n) {
    if (n > info_len) return;
    file.seekg((n - 1) * sizeof(int));
    file.read(reinterpret_cast<char*>(&tmp), sizeof(int));
}

template<class T, int info_len>
void MemoryRiver<T, info_len>::write_info(int tmp, int n) {
    if (n > info_len) return;
    file.seekp((n - 1) * sizeof(int));
    file.write(reinterpret_cast<char*>(&tmp), sizeof(int));
}

template<class T, int info_len>
int MemoryRiver<T, info_len>::write(T& t) {
    file.seekp(0, std::ios::end);
    int index = file.tellp();
    file.write(reinterpret_cast<char*>(&t), sizeof(T));
    return (index - info_len * sizeof(int)) / sizeof(T);
}

template<class T, int info_len>
void MemoryRiver<T, info_len>::update(T& t, const int index) {
    file.seekp(info_len * sizeof(int) + index * sizeof(T));
    file.write(reinterpret_cast<char*>(&t), sizeof(T));
}

template<class T, int info_len>
void MemoryRiver<T, info_len>::read(T& t, const int index) {
    file.seekg(info_len * sizeof(int) + index * sizeof(T));
    file.read(reinterpret_cast<char*>(&t), sizeof(T));
}

template<class T, int info_len>
void MemoryRiver<T, info_len>::erase(int index) {
    file.open(file_name, std::ios::out | std::ios::binary);
    int tmp = 0;
    for (int i = 0; i < info_len; ++i)
        file.write(reinterpret_cast<char*>(&tmp), sizeof(int));
    file.close();
}