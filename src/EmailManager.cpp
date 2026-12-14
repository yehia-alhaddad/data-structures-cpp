#include "EmailManager.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

// Constructor to initialize dataset paths
EmailManager::EmailManager(const std::string& datasetPath, const std::string& spamKeywordsPath)
    : datasetPath(datasetPath), spamKeywordsPath(spamKeywordsPath) {}

// Load emails from the dataset file
void EmailManager::loadEmails() {
    std::ifstream file(datasetPath);
    if (!file.is_open()) {
        std::cerr << "Error opening CSV file\n\n";
    }
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string sender, receiver, subject, content, timeSent;

        std::getline(ss, sender, ';');
        std::getline(ss, receiver, ';');
        std::getline(ss, subject, ';');
        std::getline(ss, content, ';');
        std::getline(ss, timeSent, ';');

        Email email = { sender, receiver, subject, content, timeSent, false };
        emails.push_back(email);
    }
    file.close();
}

// Load spam keywords from the file
void EmailManager::loadSpamKeywords() {
    std::ifstream file(spamKeywordsPath);
    if (!file.is_open()) {
        std::cerr << "Error opening TXT file\n\n";
    }

    std::string keyword;
    while (std::getline(file, keyword)) {
        spamKeywords.insert(keyword);
    }
    file.close();
}

// Function to detect spam based on keywords
void EmailManager::detectSpam() {
    for (auto& email : emails) {
        email.isSpam = isSpamContent(email.subject, email.content);
    }
}

// Helper function to check if subject/content contains spam keywords
bool EmailManager::isSpamContent(const std::string& subject, const std::string& content) const {
    for (const auto& keyword : spamKeywords) {
        if (subject.find(keyword) != std::string::npos || content.find(keyword) != std::string::npos) {
            return true;
        }
    }
    return false;
}

// Function to search for emails containing a specific keyword
std::vector<Email> EmailManager::searchEmails(const std::string& keyword) const {
    std::vector<Email> results;
    for (const auto& email : emails) {
        if (email.content.find(keyword) != std::string::npos ||
            email.subject.find(keyword) != std::string::npos ||
            email.sender.find(keyword) != std::string::npos ||
            email.receiver.find(keyword) != std::string::npos) {
            results.push_back(email);
        }
    }
    return results;
}

// Display a single email
void EmailManager::displayEmail(const Email& email) const {
    std::cout << "Sender: " << email.sender << "\n"
        << "Receiver: " << email.receiver << "\n"
        << "Subject: " << email.subject << "\n"
        << "Content: " << email.content << "\n"
        << "Time Sent: " << email.timeSent << "\n"
        << "Spam: " << (email.isSpam ? "Yes" : "No") << "\n"
        << "-----------------------------------\n\n";
}

// New method to display all spam emails
void EmailManager::displaySpamEmails() const {
    int spamCount = 0;
    for (const auto& email : emails) {
        if (email.isSpam) {
            ++spamCount;
        }
    }

    if (spamCount == 0) {
        std::cout << "No spam emails found.\n\n";
    }
    else {
        std::cout << "Found " << spamCount << " spam email(s)\n\n";
        for (const auto& email : emails) {
            if (email.isSpam) {
                displayEmail(email);
            }
        }
    }
}

