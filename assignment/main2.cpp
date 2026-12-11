#include "EmailManager.hpp"
// #include "InboxQueue.hpp" //FIFO
#include "InboxStack.hpp" //LIFO
#include <iostream>
#include <fstream>
#include <sstream>

// Load emails directly from the CSV file and add to InboxStack (LIFO)
void loadEmailsDirectly(InboxStack& inboxStack, const std::string& csvPath) {
    std::ifstream file(csvPath);
    if (!file.is_open()) {
        std::cerr << "Error opening CSV file: " << csvPath << "\n";
        return;
    }

    std::string line;
    bool isHeader = true;  // Skip header row
    while (std::getline(file, line)) {
        if (isHeader) {
            isHeader = false;
            continue;
        }

        std::stringstream ss(line);
        std::string sender, receiver, subject, content, timeSent;

        // Assuming CSV format: sender;receiver;subject;content;timeSent
        std::getline(ss, sender, ';');
        std::getline(ss, receiver, ';');
        std::getline(ss, subject, ';');
        std::getline(ss, content, ';');
        std::getline(ss, timeSent, ';');

        // Create an Email object and push it to the InboxStack
        Email email = { sender, receiver, subject, content, timeSent, false };
        inboxStack.push(email);
    }
    file.close();
}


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


// void manageInbox(InboxQueue& inboxQueue, const std::string& csvPath) {
//     std::cout << "Loading inbox emails directly from CSV...\n";
//     loadEmailsDirectly(inboxQueue, csvPath);
//     std::cout << "Displaying Inbox:\n";
//     inboxQueue.displayInbox();
// }


void manageInboxLIFO(InboxStack& inboxStack, const std::string& csvPath) {
    std::cout << "Loading inbox emails directly from CSV (LIFO)...\n";
    loadEmailsDirectly(inboxStack, csvPath);
    std::cout << "Displaying Inbox in LIFO Order:\n";
    inboxStack.displayInbox();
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



void managePriorityEmails(EmailManager& emailManager, PriorityQueue& priorityQueue) {
    for (const auto& email : emailManager.getEmails()) {
        int priority = 0;
        if (email.subject.find("Urgent") != std::string::npos) priority += 3;
        if (email.sender == "CEO@company.com") priority += 5;

        if (priority > 0) {
            priorityQueue.enqueue(email, priority);
        }
    }
    std::cout << "Priority emails loaded.\n";
    priorityQueue.displayPriorityEmails();
}


int main() {
    EmailManager emailManager("EmailData.csv", "SpamKeyword.txt");
    
    InboxStack inboxStack;
    emailManager.loadEmails();
    emailManager.loadSpamKeywords();
    emailManager.detectSpam();

    int choice;
    while (true) {
        displayMenu();
        std::cin >> choice;
        std::cout << std::endl;

        switch (choice) {
        case 1: // Inbox Management (LIFO)
            manageInboxLIFO(inboxStack, "EmailData.csv");  // Pass the path to your CSV file here
            break;
        case 2: // Outbox Management
            
            break;
        case 3: // Search and Retrieval
            searchEmails(emailManager);
            break;
        case 4: // Spam Detection
            emailManager.displaySpamEmails();
            break;
        case 5: // Priority Handling
            managePriorityEmails(emailManager, priorityQueue);
            break;
        
        case 6: //Exit
            std::cout << "Exiting the program.\n";
            return 0;
        default:
            std::cout << "Invalid choice, please try again.\n";
        }
    }
}
