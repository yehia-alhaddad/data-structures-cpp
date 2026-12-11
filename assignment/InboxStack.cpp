// InboxStack.cpp
#include "InboxStack.hpp"

void InboxStack::push(const Email& email) {
    Node* newNode = new Node(email);
    newNode->next = top;
    top = newNode;
}

Email InboxStack::pop() {
    if (isEmpty()) throw std::out_of_range("Inbox is empty");
    Node* temp = top;
    Email email = top->email;
    top = top->next;
    delete temp;
    return email;
}

void InboxStack::displayInbox() const {
    Node* current = top;
    while (current) {
        std::cout << "Sender: " << current->email.sender << "\n"
                  << "Receiver: " << current->email.receiver << "\n"
                  << "Subject: " << current->email.subject << "\n"
                  << "Content: " << current->email.content << "\n"
                  << "Time Sent: " << current->email.timeSent << "\n"
                  << "-----------------------------------\n";
        current = current->next;
    }
}

void InboxStack::clear() {
    while (!isEmpty()) pop();
}
