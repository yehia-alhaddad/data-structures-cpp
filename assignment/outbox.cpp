#include "EmailManager.hpp" 

int main() {
    OutboxQueue outbox;

    // Enqueue emails
    outbox.enqueue("user1@example.com", "user2@example.com", "Meeting Reminder", "Don't forget our meeting at 10 AM.");
    outbox.enqueue("user1@example.com", "user3@example.com", "Project Update", "The project update is attached.");
    outbox.enqueue("user1@example.com", "user4@example.com", "Weekly Report", "Please find the weekly report attached.");

    // Display outbox emails before sending
    std::cout << "\nDisplaying Outbox Emails (Before Sending):" << std::endl;
    outbox.display();

    std::cout << "\nSending the oldest email in the outbox:" << std::endl;
    outbox.dequeue();

    
    std::cout << "\nDisplaying Outbox Emails (After Sending):" << std::endl;
    outbox.display();

    return 0;
}
