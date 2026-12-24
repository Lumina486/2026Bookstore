#include "Utility.hpp"

bool str30_check(const std::string& str) {
    if(str.empty() || str.size() > 30) return false;
    for(char c : str) 
        if(!isalnum(c) && c != '_') return false;
    return true;
}

bool str60_check(const std::string& str) {
    if(str.empty() || str.size() > 60) return false;
    for(char c : str) 
        if(c < 0x20 || c > 0x7E || c == '"') return false;
    return true;
}

bool isbn_check(const std::string& isbn) {
    if(!isbn.empty() && isbn.size() > 20) return false;
    for(char c : isbn) 
        if(c < 0x20 || c > 0x7E) return false;
    return true;
}