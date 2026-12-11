#include "Utils.hpp"
#include <algorithm>
#include <cctype>

int Utils::columnToIndex(char col) {
    // Convert to uppercase manually
    if (col >= 'a' && col <= 'z') {
        col = col - 'a' + 'A';
    }
    if (col >= 'A' && col <= 'F') {
        return col - 'A';
    }
    return -1;
}

char Utils::indexToColumn(int index) {
    if (index >= 0 && index < 6) {
        return 'A' + index;
    }
    return '?';
}

std::string Utils::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

std::string Utils::toUpper(const std::string& str) {
    std::string result = str;
    for (size_t i = 0; i < result.length(); i++) {
        if (result[i] >= 'a' && result[i] <= 'z') {
            result[i] = result[i] - 'a' + 'A';
        }
    }
    return result;
}

bool Utils::isValidRow(int row) {
    return row >= 1 && row <= 30;
}

bool Utils::isValidColumn(char col) {
    // Convert to uppercase manually
    if (col >= 'a' && col <= 'z') {
        col = col - 'a' + 'A';
    }
    return col >= 'A' && col <= 'F';
}
