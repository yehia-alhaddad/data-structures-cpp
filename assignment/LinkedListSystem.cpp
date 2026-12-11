#include "LinkedListSystem.hpp"
#include "Utils.hpp"
#include <iostream>
#include <iomanip>

LinkedListSystem::LinkedListSystem() {
    head = nullptr;
    passengerCount = 0;
    
    // Initialize seat grid as all available
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            seatGrid[i][j] = false;
        }
    }
}

LinkedListSystem::~LinkedListSystem() {
    deleteAllNodes();
}

void LinkedListSystem::deleteAllNodes() {
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
    passengerCount = 0;
}

Node* LinkedListSystem::findNode(int passengerID) const {
    Node* current = head;
    while (current != nullptr) {
        if (current->data.passengerID == passengerID) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

bool LinkedListSystem::isSeatOccupied(int row, char column) const {
    if (!Utils::isValidRow(row) || !Utils::isValidColumn(column)) {
        return true;  // Invalid seats are considered "occupied"
    }
    int rowIdx = row - 1;
    int colIdx = Utils::columnToIndex(column);
    return seatGrid[rowIdx][colIdx];
}

void LinkedListSystem::markSeat(int row, char column, bool occupied) {
    if (!Utils::isValidRow(row) || !Utils::isValidColumn(column)) {
        return;
    }
    int rowIdx = row - 1;
    int colIdx = Utils::columnToIndex(column);
    seatGrid[rowIdx][colIdx] = occupied;
}

bool LinkedListSystem::addPassenger(const Passenger& passenger, bool silent) {
    (void)silent;  // Suppress unused parameter warning
    
    // Validate passenger data
    if (!passenger.isValid()) {
        return false;
    }
    
    // Check for duplicate PassengerID
    if (findNode(passenger.passengerID) != nullptr) {
        return false;
    }
    
    // Check if seat is available
    if (isSeatOccupied(passenger.seatRow, passenger.seatColumn)) {
        return false;
    }
    
    // Create new node
    Node* newNode = new Node(passenger);
    
    // Insert at the beginning (O(1) insertion)
    newNode->next = head;
    head = newNode;
    
    passengerCount++;
    
    // Mark seat as occupied
    markSeat(passenger.seatRow, passenger.seatColumn, true);
    
    return true;
}

bool LinkedListSystem::removePassenger(int passengerID) {
    // Empty list
    if (head == nullptr) {
        std::cerr << "Error: Passenger ID " << passengerID << " not found" << std::endl;
        return false;
    }
    
    // Check if it's the head node
    if (head->data.passengerID == passengerID) {
        Node* temp = head;
        markSeat(head->data.seatRow, head->data.seatColumn, false);
        head = head->next;
        delete temp;
        passengerCount--;
        return true;
    }
    
    // Search for the node
    Node* current = head;
    Node* previous = nullptr;
    
    while (current != nullptr && current->data.passengerID != passengerID) {
        previous = current;
        current = current->next;
    }
    
    // Not found
    if (current == nullptr) {
        std::cerr << "Error: Passenger ID " << passengerID << " not found" << std::endl;
        return false;
    }
    
    // Free the seat
    markSeat(current->data.seatRow, current->data.seatColumn, false);
    
    // Remove the node
    previous->next = current->next;
    delete current;
    passengerCount--;
    
    return true;
}

Passenger* LinkedListSystem::searchPassenger(int passengerID) const {
    Node* node = findNode(passengerID);
    if (node == nullptr) {
        return nullptr;
    }
    return &(node->data);
}

void LinkedListSystem::displayManifest() const {
    std::cout << "\n========================================" << std::endl;
    std::cout << "         PASSENGER MANIFEST" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Total Passengers: " << passengerCount << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    if (head == nullptr) {
        std::cout << "No passengers in the system." << std::endl;
        return;
    }
    
    // Create a temporary array from linked list
    Passenger* sortedPassengers = new Passenger[passengerCount];
    Node* current = head;
    int index = 0;
    while (current != nullptr) {
        sortedPassengers[index] = current->data;
        current = current->next;
        index++;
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

void LinkedListSystem::displaySeatMap() const {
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

void LinkedListSystem::displayPassengerDetails(const Passenger& passenger) const {
    std::cout << "\n--- Passenger Details ---" << std::endl;
    std::cout << "Passenger ID: " << passenger.passengerID << std::endl;
    std::cout << "Name: " << passenger.name << std::endl;
    std::cout << "Seat: " << passenger.seatRow << passenger.seatColumn << std::endl;
    std::cout << "Class: " << passenger.seatClass << std::endl;
    std::cout << "-------------------------\n" << std::endl;
}

void LinkedListSystem::displayPassengersByClass(const std::string& seatClass) const {
    std::cout << "\n>>> FILTER: PASSENGERS BY CLASS: " << seatClass << " <<<" << std::endl;
    std::cout << "++++++++++++++++++++++++++++++++++++++++" << std::endl;
    
    if (head == nullptr) {
        std::cout << "No passengers in the system." << std::endl;
        return;
    }
    
    // Extract all passengers from linked list
    Passenger* allPassengers = new Passenger[passengerCount];
    Node* current = head;
    int index = 0;
    while (current != nullptr) {
        allPassengers[index] = current->data;
        current = current->next;
        index++;
    }
    
    // Filter by class
    Passenger* filteredPassengers = new Passenger[passengerCount];
    int filteredCount = 0;
    for (int i = 0; i < passengerCount; i++) {
        if (allPassengers[i].seatClass == seatClass) {
            filteredPassengers[filteredCount] = allPassengers[i];
            filteredCount++;
        }
    }
    
    if (filteredCount == 0) {
        std::cout << "No passengers found in " << seatClass << " class." << std::endl;
        delete[] allPassengers;
        delete[] filteredPassengers;
        return;
    }
    
    // Sort by seat
    for (int i = 0; i < filteredCount - 1; i++) {
        for (int j = 0; j < filteredCount - i - 1; j++) {
            if (filteredPassengers[j].seatRow > filteredPassengers[j + 1].seatRow ||
                (filteredPassengers[j].seatRow == filteredPassengers[j + 1].seatRow && 
                 filteredPassengers[j].seatColumn > filteredPassengers[j + 1].seatColumn)) {
                Passenger temp = filteredPassengers[j];
                filteredPassengers[j] = filteredPassengers[j + 1];
                filteredPassengers[j + 1] = temp;
            }
        }
    }
    
    std::cout << std::left 
              << std::setw(12) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(8) << "Seat" 
              << std::setw(12) << "Class" << std::endl;
    std::cout << "++++++++++++++++++++++++++++++++++++++++" << std::endl;
    
    for (int i = 0; i < filteredCount; i++) {
        std::cout << std::left
                  << std::setw(12) << filteredPassengers[i].passengerID
                  << std::setw(25) << filteredPassengers[i].name
                  << std::setw(2) << filteredPassengers[i].seatRow 
                  << std::setw(6) << filteredPassengers[i].seatColumn
                  << std::setw(12) << filteredPassengers[i].seatClass << std::endl;
    }
    std::cout << "++++++++++++++++++++++++++++++++++++++++" << std::endl;
    std::cout << ">>> Total: " << filteredCount << " passengers in " << seatClass << " class <<<\n" << std::endl;
    
    delete[] allPassengers;
    delete[] filteredPassengers;
}

void LinkedListSystem::displayPassengersByRow(int row) const {
    std::cout << "\n>>> FILTER: PASSENGERS IN ROW " << row << " <<<" << std::endl;
    std::cout << "++++++++++++++++++++++++++++++++++++++++" << std::endl;
    
    if (head == nullptr) {
        std::cout << "No passengers in the system." << std::endl;
        return;
    }
    
    if (row < 1 || row > MAX_ROWS) {
        std::cout << "[ERROR] Invalid row number. Must be between 1 and " << MAX_ROWS << std::endl;
        return;
    }
    
    // Extract all passengers from linked list
    Passenger* allPassengers = new Passenger[passengerCount];
    Node* current = head;
    int index = 0;
    while (current != nullptr) {
        allPassengers[index] = current->data;
        current = current->next;
        index++;
    }
    
    // Filter by row
    Passenger* rowPassengers = new Passenger[MAX_COLS];
    int count = 0;
    for (int i = 0; i < passengerCount; i++) {
        if (allPassengers[i].seatRow == row) {
            rowPassengers[count] = allPassengers[i];
            count++;
        }
    }
    
    if (count == 0) {
        std::cout << "No passengers in row " << row << std::endl;
        delete[] allPassengers;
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
    std::cout << "++++++++++++++++++++++++++++++++++++++++" << std::endl;
    
    for (int i = 0; i < count; i++) {
        std::cout << std::left
                  << std::setw(12) << rowPassengers[i].passengerID
                  << std::setw(25) << rowPassengers[i].name
                  << std::setw(2) << rowPassengers[i].seatRow 
                  << std::setw(6) << rowPassengers[i].seatColumn
                  << std::setw(12) << rowPassengers[i].seatClass << std::endl;
    }
    std::cout << "++++++++++++++++++++++++++++++++++++++++" << std::endl;
    std::cout << ">>> Total: " << count << " passengers in row " << row << " <<<\n" << std::endl;
    
    delete[] allPassengers;
    delete[] rowPassengers;
}

int LinkedListSystem::getAvailableSeats() const {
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

void LinkedListSystem::initializePassengers(Passenger* loadedPassengers, int count) {
    for (int i = 0; i < count; i++) {
        addPassenger(loadedPassengers[i], true);  // silent=true to suppress duplicate errors
    }
}