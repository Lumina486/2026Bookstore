#pragma once

#include <fstream>
#include <iostream>
#include <string>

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
    void open();
    void initialise(string FN = "");
    void get_info(int& tmp, int n);
    void write_info(int tmp, int n);
    int write(T& t);
    void update(T& t, const int index);
    void read(T& t, const int index);
    void erase(int index);
};