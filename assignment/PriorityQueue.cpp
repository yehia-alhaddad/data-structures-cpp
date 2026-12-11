#include "PriorityQueue.hpp"

void PriorityQueue::enqueue(const Email& email, int priority) {
    Node* newNode = new Node(email, priority);
    if (isEmpty() || priority > front->priority) {
        newNode->next = front;
        front = newNode;
    } else {
        Node* current = front;
        while (current->next && current->next->priority >= priority) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
}

Email PriorityQueue::dequeue() {
    if (isEmpty()) throw std::out_of_range("Priority queue is empty");
    Node* temp = front;
    Email email = front->email;
    front = front->next;
    delete temp;
    return email;
}

void PriorityQueue::displayPriorityEmails() const {
    Node* current = front;
    while (current) {
        std::cout << "Sender: " << current->email.sender << "\n"
                  << "Subject: " << current->email.subject << "\n"
                  << "Priority: " << current->priority << "\n"
                  << "-----------------------------------\n";
        current = current->next;
    }
}

void PriorityQueue::clear() {
    while (!isEmpty()) dequeue();
}
