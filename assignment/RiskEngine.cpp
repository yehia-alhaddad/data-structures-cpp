#include "RiskEngine.hpp"
#include <cstring>

PriorityRiskQueue::PriorityRiskQueue() {
    size = 0;
}

bool PriorityRiskQueue::isEmpty() {
    return size == 0;
}

bool PriorityRiskQueue::isFull() {
    return size == MAX_RISK_LEARNERS;
}

int PriorityRiskQueue::calculateRiskScore(float averageScore, int failedAttempts) {
    int risk = 0;

    if (averageScore < 40)
        risk += 50;
    else if (averageScore < 60)
        risk += 30;
    else if (averageScore < 75)
        risk += 10;

    risk += failedAttempts * 10;

    return risk;
}

void PriorityRiskQueue::generateRecommendation(RiskLearner &learner) {
    if (learner.riskScore >= 70) {
        strcpy(learner.recommendation, "Repeat topic and attempt easier activity");
    }
    else if (learner.riskScore >= 40) {
        strcpy(learner.recommendation, "Revise weak topic and do more practice");
    }
    else {
        strcpy(learner.recommendation, "Continue current learning path");
    }
}

void PriorityRiskQueue::insertLearner(RiskLearner learner) {
    if (isFull()) {
        cout << "Priority queue is full.\n";
        return;
    }

    learner.riskScore = calculateRiskScore(learner.averageScore, learner.failedAttempts);
    generateRecommendation(learner);

    int i = size - 1;

    while (i >= 0 && learners[i].riskScore < learner.riskScore) {
        learners[i + 1] = learners[i];
        i--;
    }

    learners[i + 1] = learner;
    size++;

    cout << "Learner inserted into risk priority queue.\n";
}

void PriorityRiskQueue::displayAllRiskLearners() {
    if (isEmpty()) {
        cout << "No at-risk learners available.\n";
        return;
    }

    cout << "\n===== AT-RISK LEARNERS =====\n";
    cout << left << setw(10) << "ID"
         << setw(15) << "Name"
         << setw(15) << "Avg Score"
         << setw(15) << "Failed"
         << setw(12) << "Risk"
         << "Recommendation" << endl;

    for (int i = 0; i < size; i++) {
        cout << left << setw(10) << learners[i].learnerID
             << setw(15) << learners[i].learnerName
             << setw(15) << learners[i].averageScore
             << setw(15) << learners[i].failedAttempts
             << setw(12) << learners[i].riskScore
             << learners[i].recommendation << endl;
    }
}

void PriorityRiskQueue::displayHighestPriority() {
    if (isEmpty()) {
        cout << "No at-risk learners available.\n";
        return;
    }

    cout << "\n===== HIGHEST PRIORITY LEARNER =====\n";
    cout << "ID: " << learners[0].learnerID << endl;
    cout << "Name: " << learners[0].learnerName << endl;
    cout << "Average Score: " << learners[0].averageScore << endl;
    cout << "Failed Attempts: " << learners[0].failedAttempts << endl;
    cout << "Risk Score: " << learners[0].riskScore << endl;
    cout << "Recommendation: " << learners[0].recommendation << endl;
}

void PriorityRiskQueue::exportToFile(const char filename[]) {
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Error opening file.\n";
        return;
    }

    file << "LearnerID,LearnerName,AverageScore,FailedAttempts,RiskScore,Recommendation\n";

    for (int i = 0; i < size; i++) {
        file << learners[i].learnerID << ","
             << learners[i].learnerName << ","
             << learners[i].averageScore << ","
             << learners[i].failedAttempts << ","
             << learners[i].riskScore << ","
             << learners[i].recommendation << "\n";
    }

    file.close();
    cout << "At-risk learner list exported to " << filename << endl;
}