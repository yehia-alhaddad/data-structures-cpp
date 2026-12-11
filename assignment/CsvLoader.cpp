#include "CsvLoader.hpp"
#include "Utils.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

int CsvLoader::loadFromCsv(const std::string& filename, Passenger* passengers, int maxCapacity) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file: " << filename << std::endl;
        return 0;
    }
    
    std::string line;
    int count = 0;
    bool firstLine = true;
    
    while (std::getline(file, line) && count < maxCapacity) {
        // Skip header line
        if (firstLine) {
            firstLine = false;
            continue;
        }
        
        // Skip empty lines
        if (Utils::trim(line).empty()) {
            continue;
        }
        
        Passenger passenger;
        if (parseLine(line, passenger)) {
            passengers[count] = passenger;
            count++;
        } else {
            std::cerr << "Warning: Skipping invalid line: " << line << std::endl;
        }
    }
    
    file.close();
    std::cout << "Loaded " << count << " passengers from " << filename << std::endl;
    return count;
}

bool CsvLoader::parseLine(const std::string& line, Passenger& passenger) {
    std::string tokens[5];
    int tokenCount = 0;
    split(line, ',', tokens, tokenCount);
    
    if (tokenCount != 5) {
        return false;
    }
    
    try {
        // Parse PassengerID
        passenger.passengerID = std::stoi(Utils::trim(tokens[0]));
        
        // Parse Name
        passenger.name = Utils::trim(tokens[1]);
        
        // Parse SeatRow
        passenger.seatRow = std::stoi(Utils::trim(tokens[2]));
        
        // Parse SeatColumn
        std::string colStr = Utils::trim(tokens[3]);
        if (colStr.empty()) return false;
        passenger.seatColumn = colStr[0];
        // Convert to uppercase
        if (passenger.seatColumn >= 'a' && passenger.seatColumn <= 'z') {
            passenger.seatColumn = passenger.seatColumn - 'a' + 'A';
        }
        
        // Parse Class
        passenger.seatClass = Utils::trim(tokens[4]);
        
        // Validate data
        if (passenger.passengerID <= 0 || passenger.name.empty() ||
            !Utils::isValidRow(passenger.seatRow) || 
            !Utils::isValidColumn(passenger.seatColumn)) {
            return false;
        }
        
        return true;
    } catch (...) {
        return false;
    }
}

void CsvLoader::split(const std::string& str, char delimiter, std::string* tokens, int& tokenCount) {
    tokenCount = 0;
    std::stringstream ss(str);
    std::string token;
    
    while (std::getline(ss, token, delimiter) && tokenCount < 5) {
        tokens[tokenCount++] = token;
    }
}
