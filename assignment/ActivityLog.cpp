#include "ActivityLog.hpp"
#include <cstring>

CircularActivityLog::CircularActivityLog() {
    front = 0;
    rear = -1;
    count = 0;
}

bool CircularActivityLog::isEmpty() {
    return count == 0;
}

bool CircularActivityLog::isFull() {
    return count == MAX_LOGS;
}

void CircularActivityLog::addLog(ActivityRecord record) {
    if (isFull()) {
        front = (front + 1) % MAX_LOGS;  
        count--;
    }

    rear = (rear + 1) % MAX_LOGS;
    logs[rear] = record;
    count++;

    cout << "Activity log added successfully.\n";
}

void CircularActivityLog::displayAllLogs() {
    if (isEmpty()) {
        cout << "No activity logs available.\n";
        return;
    }

    cout << "\n===== CURRENT ACTIVITY LOGS =====\n";
    cout << left << setw(10) << "Act ID"
         << setw(15) << "Learner"
         << setw(15) << "Topic"
         << setw(12) << "Difficulty"
         << setw(8) << "Score" << endl;

    for (int i = 0; i < count; i++) {
        int index = (front + i) % MAX_LOGS;
        cout << left << setw(10) << logs[index].activityID
             << setw(15) << logs[index].learnerName
             << setw(15) << logs[index].topic
             << setw(12) << logs[index].difficulty
             << setw(8) << logs[index].score << endl;
    }
}

void CircularActivityLog::filterByLearner(const char name[]) {
    if (isEmpty()) {
        cout << "No activity logs available.\n";
        return;
    }

    bool found = false;

    cout << "\n===== LOGS FOR " << name << " =====\n";
    cout << left << setw(10) << "Act ID"
         << setw(15) << "Learner"
         << setw(15) << "Topic"
         << setw(12) << "Difficulty"
         << setw(8) << "Score" << endl;

    for (int i = 0; i < count; i++) {
        int index = (front + i) % MAX_LOGS;
        if (strcmp(logs[index].learnerName, name) == 0) {
            cout << left << setw(10) << logs[index].activityID
                 << setw(15) << logs[index].learnerName
                 << setw(15) << logs[index].topic
                 << setw(12) << logs[index].difficulty
                 << setw(8) << logs[index].score << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No records found for learner: " << name << endl;
    }
}

void CircularActivityLog::exportToCSV(const char filename[]) {
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Error opening file.\n";
        return;
    }

    file << "ActivityID,LearnerName,Topic,Difficulty,Score\n";

    for (int i = 0; i < count; i++) {
        int index = (front + i) % MAX_LOGS;
        file << logs[index].activityID << ","
             << logs[index].learnerName << ","
             << logs[index].topic << ","
             << logs[index].difficulty << ","
             << logs[index].score << "\n";
    }

    file.close();
    cout << "Logs exported successfully to " << filename << endl;
}