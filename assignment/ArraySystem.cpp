#include "ArraySystem.hpp"
#include "Utils.hpp"
#include <iostream>
#include <iomanip>
#include <cstring>

ArraySystem::ArraySystem() {
    capacity = INITIAL_CAPACITY;
    passengers = new Passenger[capacity];
    passengerCount = 0;
    
    // Initialize seat grid as all available
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            seatGrid[i][j] = false;
        }
    }
}

ArraySystem::~ArraySystem() {
    delete[] passengers;
}

void ArraySystem::resizeArray() {
    int newCapacity = capacity * 2;
    Passenger* newPassengers = new Passenger[newCapacity];
    
    // Copy existing passengers
    for (int i = 0; i < passengerCount; i++) {
        newPassengers[i] = passengers[i];
    }
    
    delete[] passengers;
    passengers = newPassengers;
    capacity = newCapacity;
}

int ArraySystem::findPassengerIndex(int passengerID) const {
    for (int i = 0; i < passengerCount; i++) {
        if (passengers[i].passengerID == passengerID) {
            return i;
        }
    }
    return -1;
}

bool ArraySystem::isSeatOccupied(int row, char column) const {
    if (!Utils::isValidRow(row) || !Utils::isValidColumn(column)) {
        return true;  // Invalid seats are considered "occupied"
    }
    int rowIdx = row - 1;
    int colIdx = Utils::columnToIndex(column);
    return seatGrid[rowIdx][colIdx];
}

void ArraySystem::markSeat(int row, char column, bool occupied) {
    if (!Utils::isValidRow(row) || !Utils::isValidColumn(column)) {
        return;
    }
    int rowIdx = row - 1;
    int colIdx = Utils::columnToIndex(column);
    seatGrid[rowIdx][colIdx] = occupied;
}

bool ArraySystem::addPassenger(const Passenger& passenger, bool silent) {
    (void)silent;  // Suppress unused parameter warning
    
    // Validate passenger data
    if (!passenger.isValid()) {
        return false;
    }
    
    // Check for duplicate PassengerID
    if (findPassengerIndex(passenger.passengerID) != -1) {
        return false;
    }
    
    // Check if seat is available
    if (isSeatOccupied(passenger.seatRow, passenger.seatColumn)) {
        return false;
    }
    
    // Resize array if needed
    if (passengerCount >= capacity) {
        resizeArray();
    }
    
    // Add passenger
    passengers[passengerCount] = passenger;
    passengerCount++;
    
    // Mark seat as occupied
    markSeat(passenger.seatRow, passenger.seatColumn, true);
    
    return true;
}

bool ArraySystem::removePassenger(int passengerID) {
    int index = findPassengerIndex(passengerID);
    if (index == -1) {
        std::cerr << "Error: Passenger ID " << passengerID << " not found" << std::endl;
        return false;
    }
    
    // Free the seat
    markSeat(passengers[index].seatRow, passengers[index].seatColumn, false);
    
    // Shift all passengers after this one to the left
    for (int i = index; i < passengerCount - 1; i++) {
        passengers[i] = passengers[i + 1];
    }
    
    passengerCount--;
    return true;
}

Passenger* ArraySystem::searchPassenger(int passengerID) const {
    int index = findPassengerIndex(passengerID);
    if (index == -1) {
        return nullptr;
    }
    return &passengers[index];
}

void ArraySystem::displayManifest() const {
    std::cout << "\n========================================" << std::endl;
    std::cout << "         PASSENGER MANIFEST" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Total Passengers: " << passengerCount << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    if (passengerCount == 0) {
        std::cout << "No passengers in the system." << std::endl;
        return;
    }
    
    // Create a temporary array and copy passengers
    Passenger* sortedPassengers = new Passenger[passengerCount];
    for (int i = 0; i < passengerCount; i++) {
        sortedPassengers[i] = passengers[i];
    }
    
    // Sort by seat row, then by seat column
    for (int i = 0; i < passengerCount - 1; i++) {
        for (int j = 0; j < passengerCount - i - 1; j++) {
            if (sortedPassengers[j].seatRow > sortedPassengers[j + 1].seatRow ||
                (sortedPassengers[j].seatRow == sortedPassengers[j + 1].seatRow && 
                 sortedPassengers[j].seatColumn > sortedPassengers[j + 1].seatColumn)) {
                Passenger temp = sortedPassengers[j];
                sortedPassengers[j] = sortedPassengers[j + 1];
                sortedPassengers[j + 1] = temp;
            }
        }
    }
    
    std::cout << std::left 
              << std::setw(12) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(8) << "Seat" 
              << std::setw(12) << "Class" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    for (int i = 0; i < passengerCount; i++) {
        std::cout << std::left
                  << std::setw(12) << sortedPassengers[i].passengerID
                  << std::setw(25) << sortedPassengers[i].name
                  << std::setw(2) << sortedPassengers[i].seatRow 
                  << std::setw(6) << sortedPassengers[i].seatColumn
                  << std::setw(12) << sortedPassengers[i].seatClass << std::endl;
    }
    std::cout << "========================================\n" << std::endl;
    
    delete[] sortedPassengers;
}

void ArraySystem::displaySeatMap() const {
    std::cout << "\n========================================" << std::endl;
    std::cout << "           SEATING CHART" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Legend: [X] = Occupied  [ ] = Available" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    // Display column headers
    std::cout << "Row  ";
    for (int col = 0; col < MAX_COLS; col++) {
        std::cout << "  " << Utils::indexToColumn(col) << " ";
    }
    std::cout << std::endl;
    std::cout << "     ";
    for (int col = 0; col < MAX_COLS; col++) {
        std::cout << "----";
    }
    std::cout << std::endl;
    
    // Display rows
    for (int row = 0; row < MAX_ROWS; row++) {
        std::cout << std::setw(2) << std::right << (row + 1) << " | ";
        for (int col = 0; col < MAX_COLS; col++) {
            if (seatGrid[row][col]) {
                std::cout << "[X] ";
            } else {
                std::cout << "[ ] ";
            }
        }
        
        // Add class labels
        if (row == 0) std::cout << " <- First Class";
        else if (row == 3) std::cout << " <- Business Class";
        else if (row == 10) std::cout << " <- Economy Class";
        
        std::cout << std::endl;
    }
    
    std::cout << "========================================\n" << std::endl;
}

void ArraySystem::displayPassengerDetails(const Passenger& passenger) const {
    std::cout << "\n--- Passenger Details ---" << std::endl;
    std::cout << "Passenger ID: " << passenger.passengerID << std::endl;
    std::cout << "Name: " << passenger.name << std::endl;
    std::cout << "Seat: " << passenger.seatRow << passenger.seatColumn << std::endl;
    std::cout << "Class: " << passenger.seatClass << std::endl;
    std::cout << "-------------------------\n" << std::endl;
}

void ArraySystem::displayPassengersByClass(const std::string& seatClass) const {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  PASSENGERS BY CLASS: " << seatClass << std::endl;
    std::cout << "========================================" << std::endl;
    
    if (passengerCount == 0) {
        std::cout << "No passengers in the system." << std::endl;
        return;
    }
    
    // Create temporary array and copy passengers
    Passenger* sortedPassengers = new Passenger[passengerCount];
    int filteredCount = 0;
    
    for (int i = 0; i < passengerCount; i++) {
        if (passengers[i].seatClass == seatClass) {
            sortedPassengers[filteredCount] = passengers[i];
            filteredCount++;
        }
    }
    
    if (filteredCount == 0) {
        std::cout << "No passengers found in " << seatClass << " class." << std::endl;
        delete[] sortedPassengers;
        return;
    }
    
    // Sort by seat
    for (int i = 0; i < filteredCount - 1; i++) {
        for (int j = 0; j < filteredCount - i - 1; j++) {
            if (sortedPassengers[j].seatRow > sortedPassengers[j + 1].seatRow ||
                (sortedPassengers[j].seatRow == sortedPassengers[j + 1].seatRow && 
                 sortedPassengers[j].seatColumn > sortedPassengers[j + 1].seatColumn)) {
                Passenger temp = sortedPassengers[j];
                sortedPassengers[j] = sortedPassengers[j + 1];
                sortedPassengers[j + 1] = temp;
            }
        }
    }
    
    std::cout << std::left 
              << std::setw(12) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(8) << "Seat" 
              << std::setw(12) << "Class" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    for (int i = 0; i < filteredCount; i++) {
        std::cout << std::left
                  << std::setw(12) << sortedPassengers[i].passengerID
                  << std::setw(25) << sortedPassengers[i].name
                  << std::setw(2) << sortedPassengers[i].seatRow 
                  << std::setw(6) << sortedPassengers[i].seatColumn
                  << std::setw(12) << sortedPassengers[i].seatClass << std::endl;
    }
    std::cout << "========================================" << std::endl;
    std::cout << "Total: " << filteredCount << " passengers in " << seatClass << " class\n" << std::endl;
    
    delete[] sortedPassengers;
}

void ArraySystem::displayPassengersByRow(int row) const {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  PASSENGERS IN ROW " << row << std::endl;
    std::cout << "========================================" << std::endl;
    
    if (passengerCount == 0) {
        std::cout << "No passengers in the system." << std::endl;
        return;
    }
    
    if (row < 1 || row > MAX_ROWS) {
        std::cout << "[ERROR] Invalid row number. Must be between 1 and " << MAX_ROWS << std::endl;
        return;
    }
    
    // Create temporary array for passengers in this row
    Passenger* rowPassengers = new Passenger[MAX_COLS];
    int count = 0;
    
    for (int i = 0; i < passengerCount; i++) {
        if (passengers[i].seatRow == row) {
            rowPassengers[count] = passengers[i];
            count++;
        }
    }
    
    if (count == 0) {
        std::cout << "No passengers in row " << row << std::endl;
        delete[] rowPassengers;
        return;
    }
    
    // Sort by column
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (rowPassengers[j].seatColumn > rowPassengers[j + 1].seatColumn) {
                Passenger temp = rowPassengers[j];
                rowPassengers[j] = rowPassengers[j + 1];
                rowPassengers[j + 1] = temp;
            }
        }
    }
    
    std::cout << std::left 
              << std::setw(12) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(8) << "Seat" 
              << std::setw(12) << "Class" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    for (int i = 0; i < count; i++) {
        std::cout << std::left
                  << std::setw(12) << rowPassengers[i].passengerID
                  << std::setw(25) << rowPassengers[i].name
                  << std::setw(2) << rowPassengers[i].seatRow 
                  << std::setw(6) << rowPassengers[i].seatColumn
                  << std::setw(12) << rowPassengers[i].seatClass << std::endl;
    }
    std::cout << "========================================" << std::endl;
    std::cout << "Total: " << count << " passengers in row " << row << "\n" << std::endl;
    
    delete[] rowPassengers;
}

int ArraySystem::getAvailableSeats() const {
    int occupied = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (seatGrid[i][j]) {
                occupied++;
            }
        }
    }
    return (MAX_ROWS * MAX_COLS) - occupied;
}

void ArraySystem::initializePassengers(Passenger* loadedPassengers, int count) {
    for (int i = 0; i < count; i++) {
        addPassenger(loadedPassengers[i], true);  // silent=true to suppress duplicate errors
    }
}