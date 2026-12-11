#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <string>
#include "LinkedListSystem.hpp"
#include "CsvLoader.hpp"
#include "Passenger.hpp"

// Helper function to convert string to proper case (First Letter Capital)
std::string toPropperCase(std::string str) {
    if (str.empty()) return str;
    str[0] = std::toupper(str[0]);
    for (size_t i = 1; i < str.length(); i++) {
        str[i] = std::tolower(str[i]);
    }
    return str;
}

void displayMenu() {
    std::cout << "\n<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>" << std::endl;
    std::cout << "   *** RESERVATION SYSTEM - LINKED LIST IMPLEMENTATION ***" << std::endl;
    std::cout << "<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>" << std::endl;
    std::cout << "[1] View Full Passenger Manifest" << std::endl;
    std::cout << "[2] View Seat Layout" << std::endl;
    std::cout << "[3] Find Passenger Details" << std::endl;
    std::cout << "[4] Make New Reservation" << std::endl;
    std::cout << "[5] Cancel Reservation" << std::endl;
    std::cout << "[6] View System Statistics" << std::endl;
    std::cout << "[7] Filter Passengers by Class" << std::endl;
    std::cout << "[8] Filter Passengers by Row" << std::endl;
    std::cout << "[0] EXIT" << std::endl;
    std::cout << "<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>" << std::endl;
    std::cout << "Select an option: ";
}

void demonstrateOperations(LinkedListSystem& system) {
    std::cout << "\n=======================================" << std::endl;
    std::cout << "   DEMONSTRATION OF OPERATIONS" << std::endl;
    std::cout << "=======================================\n" << std::endl;
    
    // 1. Display initial manifest
    std::cout << "\n[DEMO 1] Initial Passenger Manifest (showing all passengers):" << std::endl;
    system.displayManifest();
    
    // 2. Display seat map
    std::cout << "\n[DEMO 2] Seating Chart:" << std::endl;
    system.displaySeatMap();
    
    // 3. Search operation
    std::cout << "\n[DEMO 3] Search Operation - Finding Passenger ID 100025:" << std::endl;
    Passenger* found = system.searchPassenger(100025);
    if (found != nullptr) {
        system.displayPassengerDetails(*found);
    } else {
        std::cout << "Passenger not found." << std::endl;
    }
    
    // 4. Add new passenger
    std::cout << "\n[DEMO 4] Reservation - Adding New Passenger:" << std::endl;
    Passenger newPassenger(999999, "Jane Smith", 15, 'A', "Economy");
    if (system.addPassenger(newPassenger)) {
        std::cout << "Successfully added passenger " << newPassenger.passengerID << std::endl;
        system.displayPassengerDetails(newPassenger);
    }
    
    // Verify addition
    std::cout << "\n[DEMO 4a] Verification - Searching for newly added passenger:" << std::endl;
    Passenger* verified = system.searchPassenger(999999);
    if (verified != nullptr) {
        system.displayPassengerDetails(*verified);
    }
    
    // 5. Delete operation
    std::cout << "\n[DEMO 5] Cancellation - Removing Passenger ID 100000:" << std::endl;
    if (system.removePassenger(100000)) {
        std::cout << "Successfully removed passenger 100000" << std::endl;
    }
    
    // Verify deletion
    std::cout << "\n[DEMO 5a] Verification - Searching for deleted passenger:" << std::endl;
    Passenger* deleted = system.searchPassenger(100000);
    if (deleted == nullptr) {
        std::cout << "Passenger 100000 not found (successfully deleted)." << std::endl;
    }
    
    // 6. Display updated statistics
    std::cout << "\n[DEMO 6] System Statistics:" << std::endl;
    std::cout << "Total Passengers: " << system.getPassengerCount() << std::endl;
    std::cout << "Available Seats: " << system.getAvailableSeats() << std::endl;
    std::cout << "Occupied Seats: " << (180 - system.getAvailableSeats()) << std::endl;
    
    std::cout << "\n=======================================\n" << std::endl;
}

int main() {
    LinkedListSystem system;
    
    std::cout << "========================================" << std::endl;
    std::cout << "  FLIGHT RESERVATION & SEATING SYSTEM" << std::endl;
    std::cout << "    Linked List-Based Implementation" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    // Load data from CSV
    std::cout << "Loading passenger data from CSV..." << std::endl;
    const int MAX_LOAD = 15000;  // Dataset has 10,000 records
    Passenger* loadedPassengers = new Passenger[MAX_LOAD];
    int loadedCount = CsvLoader::loadFromCsv("Flite_passenger Dataset.csv", loadedPassengers, MAX_LOAD);
    
    if (loadedCount == 0) {
        std::cerr << "Failed to load passenger data. Exiting..." << std::endl;
        delete[] loadedPassengers;
        return 1;
    }
    
    // Initialize system with loaded passengers (silently - no duplicate errors displayed)
    std::cout << "Initializing flight reservation system..." << std::endl;
    int initialCount = loadedCount;
    system.initializePassengers(loadedPassengers, loadedCount);
    delete[] loadedPassengers;
    
    std::cout << "[OK] Loaded " << initialCount << " passenger entries from CSV" << std::endl;
    std::cout << "[OK] Initialized with " << system.getPassengerCount() << " unique passengers" << std::endl;
    std::cout << "     (Duplicates rejected: " << (initialCount - system.getPassengerCount()) << ")" << std::endl;
    
    // Interactive menu
    int choice;
    bool running = true;
    
    while (running) {
        displayMenu();
        
        // Input validation loop
        while (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "\n[ERROR]: Please enter a valid number (0-6)!" << std::endl;
            displayMenu();
        }
        std::cin.ignore(10000, '\n');
        
        switch (choice) {
            case 1: {
                system.displayManifest();
                break;
            }
            case 2: {
                system.displaySeatMap();
                break;
            }
            case 3: {
                int searchID;
                std::cout << "\n--- Search Passenger ---" << std::endl;
                std::cout << "Enter Passenger ID: ";
                
                // Validate ID input
                if (!(std::cin >> searchID)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    std::cout << "[ERROR]: Invalid ID format. Please enter a valid number." << std::endl;
                    break;
                }
                std::cin.ignore(10000, '\n');
                
                if (searchID <= 0) {
                    std::cout << "[ERROR]: Passenger ID must be a positive number." << std::endl;
                    break;
                }
                
                Passenger* found = system.searchPassenger(searchID);
                if (found != nullptr) {
                    std::cout << "\n[FOUND] Passenger Details:" << std::endl;
                    system.displayPassengerDetails(*found);
                } else {
                    std::cout << "[ERROR]: Passenger ID " << searchID << " not found in the system." << std::endl;
                }
                break;
            }
            case 4: {
                int id, row;
                char col;
                std::string name, seatClass;
                
                std::cout << "\n--- Add New Passenger Reservation ---" << std::endl;
                
                // Validate Passenger ID
                std::cout << "Enter Passenger ID: ";
                if (!(std::cin >> id)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    std::cout << "[ERROR]: Invalid ID format." << std::endl;
                    break;
                }
                
                if (id <= 0) {
                    std::cout << "[ERROR]: Passenger ID must be positive." << std::endl;
                    break;
                }
                
                // Check if ID already exists
                if (system.searchPassenger(id) != nullptr) {
                    std::cout << "[ERROR]: Passenger with ID " << id << " already exists!" << std::endl;
                    std::cin.ignore(10000, '\n');
                    break;
                }
                
                std::cin.ignore(10000, '\n');
                
                // Validate Name
                std::cout << "Enter Name: ";
                std::getline(std::cin, name);
                if (name.empty()) {
                    std::cout << "[ERROR]: Name cannot be empty." << std::endl;
                    break;
                }
                
                // Validate Row
                std::cout << "Enter Seat Row (1-30): ";
                if (!(std::cin >> row)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    std::cout << "[ERROR]: Invalid row number." << std::endl;
                    break;
                }
                
                if (row < 1 || row > 30) {
                    std::cout << "[ERROR]: Seat row must be between 1 and 30." << std::endl;
                    break;
                }
                
                // Validate Column
                std::cout << "Enter Seat Column (A-F): ";
                std::cin >> col;
                col = (col >= 'a' && col <= 'z') ? (col - 'a' + 'A') : col;
                
                if (col < 'A' || col > 'F') {
                    std::cout << "[ERROR]: Seat column must be A-F." << std::endl;
                    std::cin.ignore(10000, '\n');
                    break;
                }
                
                std::cin.ignore(10000, '\n');
                
                // Validate Class
                std::cout << "Enter Class (First/Business/Economy): ";
                std::getline(std::cin, seatClass);
                
                // Convert to proper case for case-insensitive matching
                seatClass = toPropperCase(seatClass);
                
                if (seatClass != "First" && seatClass != "Business" && seatClass != "Economy") {
                    std::cout << "[ERROR] Class must be 'First', 'Business', or 'Economy'." << std::endl;
                    break;
                }
                
                Passenger newPass(id, name, row, col, seatClass);
                if (system.addPassenger(newPass)) {
                    std::cout << "\n[SUCCESS] Passenger added successfully!" << std::endl;
                    system.displayPassengerDetails(newPass);
                } else {
                    std::cout << "\n[ERROR]: Failed to add passenger. Seat may already be occupied." << std::endl;
                }
                break;
            }
            case 5: {
                int deleteID;
                std::cout << "\n--- Cancel Reservation ---" << std::endl;
                std::cout << "Enter Passenger ID to cancel: ";
                
                // Validate ID input
                if (!(std::cin >> deleteID)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    std::cout << "[ERROR]: Invalid ID format." << std::endl;
                    break;
                }
                std::cin.ignore(10000, '\n');
                
                if (deleteID <= 0) {
                    std::cout << "[ERROR]: Passenger ID must be positive." << std::endl;
                    break;
                }
                
                // Confirm deletion
                Passenger* toDelete = system.searchPassenger(deleteID);
                if (toDelete == nullptr) {
                    std::cout << "[ERROR]: Passenger ID " << deleteID << " not found." << std::endl;
                    break;
                }
                
                std::cout << "Passenger to cancel:\n";
                system.displayPassengerDetails(*toDelete);
                std::cout << "\nAre you sure you want to cancel this reservation? (yes/no): ";
                
                std::string confirm;
                std::getline(std::cin, confirm);
                
                if (confirm == "yes" || confirm == "YES" || confirm == "y" || confirm == "Y") {
                    if (system.removePassenger(deleteID)) {
                        std::cout << "[SUCCESS] Reservation cancelled successfully!" << std::endl;
                    }
                } else {
                    std::cout << "Cancellation aborted." << std::endl;
                }
                break;
            }
            case 6: {
                std::cout << "\n>>> SYSTEM STATISTICS <<<" << std::endl;
                std::cout << "Total Passengers: " << system.getPassengerCount() << std::endl;
                std::cout << "Available Seats: " << system.getAvailableSeats() << std::endl;
                std::cout << "Occupied Seats: " << (180 - system.getAvailableSeats()) << std::endl;
                std::cout << "Occupancy Rate: " << std::fixed << std::setprecision(1) 
                          << ((180 - system.getAvailableSeats()) / 180.0 * 100) << "%" << std::endl;
                std::cout << ">>>>>>>>>>>>>>>>>>>>>>>>\n" << std::endl;
                break;
            }
            case 7: {
                std::string filterClass;
                std::cout << "\n>>> FILTER BY CLASS <<<" << std::endl;
                std::cout << "Enter Class (First/Business/Economy): ";
                std::getline(std::cin, filterClass);
                
                filterClass = toPropperCase(filterClass);
                
                if (filterClass != "First" && filterClass != "Business" && filterClass != "Economy") {
                    std::cout << "[ERROR] Class must be 'First', 'Business', or 'Economy'." << std::endl;
                } else {
                    system.displayPassengersByClass(filterClass);
                }
                break;
            }
            case 8: {
                int filterRow;
                std::cout << "\n>>> FILTER BY ROW <<<" << std::endl;
                std::cout << "Enter Row Number (1-30): ";
                
                if (!(std::cin >> filterRow)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    std::cout << "[ERROR]: Invalid row number." << std::endl;
                    break;
                }
                std::cin.ignore(10000, '\n');
                
                system.displayPassengersByRow(filterRow);
                break;
            }
            case 0: {
                std::cout << "\nThank you for using the Reservation System!" << std::endl;
                running = false;
                break;
            }
            default: {
                std::cout << "[ERROR]: Invalid choice. Please enter a valid option." << std::endl;
                break;
            }
        }
    }
    
    return 0;
}
