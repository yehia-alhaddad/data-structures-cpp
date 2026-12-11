#include "EmailManager.hpp"
#include <iostream>

void displayMenu() {
    std::cout << "==================== Email Program ====================\n"
        << "1. Inbox Management\n"
        << "2. Outbox Management\n"
        << "3. Search and Retrieval\n"
        << "4. Spam Detection\n"
        << "5. Priority Handling\n"
        << "6. Exit\n"
        << "========================================================\n"
        << "Enter your choice: ";
}

void searchEmails(EmailManager& emailManager) {
    std::string keyword;
    std::cout << "Enter a keyword to search for emails: ";
    std::cin >> keyword;
    std::cout << std::endl;

    auto results = emailManager.searchEmails(keyword);
    if (results.empty()) {
        std::cout << "No emails found containing the keyword: " << keyword << "\n\n";
    }
    else {
        std::cout << "Found " << results.size() << " email(s) containing the keyword: " << keyword << "\n\n";
        for (const auto& email : results) {
            emailManager.displayEmail(email);
        }
    }
}

int main() {
    EmailManager emailManager("EmailData.csv", "SpamKeyword.txt");
    emailManager.loadEmails();
    emailManager.loadSpamKeywords();
    emailManager.detectSpam();

    int choice;
    while (true) {
        displayMenu();
        std::cin >> choice;
        std::cout << std::endl;

        switch (choice) {
        case 1: // Inbox Management
        case 2: // Outbox Management
        case 3: // Search and Retrieval
            searchEmails(emailManager);
            break;
        case 4: // Spam Detection
            emailManager.displaySpamEmails();
            break;
        case 5: // Priority Handling
        case 6: //Exit
            std::cout << "Exiting the program.\n";
            return 0;
        default:
            std::cout << "Invalid choice, please try again.\n";
        }
    }
}
