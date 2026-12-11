#include "RiskEngine.hpp"
#include <cstring>

int main() {
    PriorityRiskQueue riskQueue;
    int choice;

    do {
        cout << "\n===== TASK 4 - RISK ENGINE MENU =====\n";
        cout << "1. Add Learner Risk Record\n";
        cout << "2. View All At-Risk Learners\n";
        cout << "3. View Highest Priority Learner\n";
        cout << "4. Export At-Risk Learners\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            RiskLearner learner;

            cout << "Enter Learner ID: ";
            cin >> learner.learnerID;
            cin.ignore();

            cout << "Enter Learner Name: ";
            cin.getline(learner.learnerName, 50);

            cout << "Enter Average Score: ";
            cin >> learner.averageScore;

            cout << "Enter Failed Attempts: ";
            cin >> learner.failedAttempts;
            cin.ignore();

            riskQueue.insertLearner(learner);
        }
        else if (choice == 2) {
            riskQueue.displayAllRiskLearners();
        }
        else if (choice == 3) {
            riskQueue.displayHighestPriority();
        }
        else if (choice == 4) {
            riskQueue.exportToFile("risk_report.csv");
        }
        else if (choice == 5) {
            cout << "Exiting Task 4...\n";
        }
        else {
            cout << "Invalid choice.\n";
        }

    } while (choice != 5);

    return 0;
}