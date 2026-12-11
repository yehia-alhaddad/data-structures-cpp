/*
 * ============================================================
 *  Task        : 1 — Learner Registration & Session Management
 *  Module      : PLAPS (Programming Learning Analytics &
 *                Personalization System)
 *  Institution : Asia Pacific University
 *  Description : Implementation of LearnerManager.
 *                - Custom array-based QUEUE (LearnerQueue) for
 *                  the registration / waiting list.
 *                - Custom array-based QUEUE (SessionQueue) with
 *                  fixed capacity for the active session.
 *  Author      : [Your Name]
 *  Date        : 2026-03-16
 * ============================================================
 */

#include "LearnerManager.hpp"

#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using std::cin;
using std::cout;
using std::endl;
using std::setw;
using std::left;
using std::string;


// ═══════════════════════════════════════════════════════════
//  LearnerQueue Implementation
// ═══════════════════════════════════════════════════════════

LearnerQueue::LearnerQueue() : count(0) {}

// Adds a learner to the REAR of the queue — O(1)
// The learner who registers last will be admitted last,
// preserving the fairness of the registration order.
bool LearnerQueue::enqueue(const Learner& learner) {
    if (isFull()) return false;
    data[count] = learner;
    count++;
    return true;
}

// Removes the learner at the FRONT of the queue — O(n)
// After removal every remaining element shifts one position
// left so the front is always at index 0. The O(n) cost is
// acceptable for a prototype with a small number of learners.
bool LearnerQueue::dequeue(Learner& out) {
    if (isEmpty()) return false;
    out = data[0];                          // Capture front element
    for (int i = 0; i < count - 1; i++) {
        data[i] = data[i + 1];             // Shift left
    }
    count--;
    return true;
}

// Returns the front element without removing it — O(1)
bool LearnerQueue::peek(Learner& out) const {
    if (isEmpty()) return false;
    out = data[0];
    return true;
}

bool           LearnerQueue::isEmpty() const { return count == 0; }
bool           LearnerQueue::isFull()  const { return count >= MAX_SIZE; }
int            LearnerQueue::size()    const { return count; }
const Learner* LearnerQueue::getData() const { return data; }


// ═══════════════════════════════════════════════════════════
//  SessionQueue Implementation
// ═══════════════════════════════════════════════════════════

SessionQueue::SessionQueue() : count(0) {}

// Admits a learner into the active session — O(1)
// If isFull() returns true the caller shows an informative
// message and leaves the learner in the registration queue.
bool SessionQueue::enqueue(const Learner& learner) {
    if (isFull()) return false;
    data[count] = learner;
    count++;
    return true;
}

// Removes the front learner from the session — O(n)
// Called when a learner voluntarily exits or is forced out
// to free up a seat for waiting learners.
bool SessionQueue::dequeue(Learner& out) {
    if (isEmpty()) return false;
    out = data[0];
    for (int i = 0; i < count - 1; i++) {
        data[i] = data[i + 1];
    }
    count--;
    return true;
}

bool           SessionQueue::peek(Learner& out) const {
    if (isEmpty()) return false;
    out = data[0];
    return true;
}

bool           SessionQueue::isEmpty() const { return count == 0; }
bool           SessionQueue::isFull()  const { return count >= MAX_SESSION; }
int            SessionQueue::size()    const { return count; }
const Learner* SessionQueue::getData() const { return data; }


// ═══════════════════════════════════════════════════════════
//  LearnerManager — Private Helpers
// ═══════════════════════════════════════════════════════════

// Prints the column header for the learner table.
void LearnerManager::printTableHeader() {
    cout << "  "
         << left << setw(5)  << "No."
         << left << setw(6)  << "ID"
         << left << setw(20) << "Name"
         << left << setw(12) << "StudentID"
         << left << setw(32) << "Email"
         << left << setw(28) << "Programme"
         << endl;
    cout << "  " << string(100, '-') << endl;
}

// Prints one formatted row for a learner.
void LearnerManager::printLearnerRow(int rowNum, const Learner& l) {
    cout << "  "
         << left << setw(5)  << rowNum
         << left << setw(6)  << l.learnerID
         << left << setw(20) << l.name
         << left << setw(12) << l.studentID
         << left << setw(32) << l.email
         << left << setw(28) << l.programme
         << endl;
}


// ═══════════════════════════════════════════════════════════
//  LearnerManager — Constructor
// ═══════════════════════════════════════════════════════════

LearnerManager::LearnerManager() : nextID(1001) {}


// ═══════════════════════════════════════════════════════════
//  1. registerLearner()
//  Prompts the user for learner details, auto-assigns an ID,
//  then enqueues the learner into the registration queue.
//
//  DATA STRUCTURE: LearnerQueue (FIFO)
//  Enqueue is O(1) — a simple array append at [count].
// ═══════════════════════════════════════════════════════════
void LearnerManager::registerLearner() {
    if (registrationQueue.isFull()) {
        cout << "\n  [ERROR] Registration queue is full ("
             << LearnerQueue::MAX_SIZE
             << " learners maximum). Cannot register more.\n" << endl;
        return;
    }

    Learner newLearner;
    newLearner.learnerID = nextID++;

    cout << "\n  ── Register New Learner ─────────────────────" << endl;
    cout << "  Assigned Learner ID : " << newLearner.learnerID << endl;

    cout << "  Full Name           : ";
    std::getline(cin, newLearner.name);
    // Basic non-empty validation
    while (newLearner.name.empty()) {
        cout << "  [ERROR] Name cannot be empty. Full Name: ";
        std::getline(cin, newLearner.name);
    }

    cout << "  Student ID (e.g. TP012345) : ";
    std::getline(cin, newLearner.studentID);
    while (newLearner.studentID.empty()) {
        cout << "  [ERROR] Student ID cannot be empty. Student ID: ";
        std::getline(cin, newLearner.studentID);
    }

    cout << "  Email Address       : ";
    std::getline(cin, newLearner.email);
    while (newLearner.email.empty()) {
        cout << "  [ERROR] Email cannot be empty. Email: ";
        std::getline(cin, newLearner.email);
    }

    cout << "  Programme           : ";
    std::getline(cin, newLearner.programme);
    while (newLearner.programme.empty()) {
        cout << "  [ERROR] Programme cannot be empty. Programme: ";
        std::getline(cin, newLearner.programme);
    }

    // Enqueue into the registration waiting queue — O(1)
    registrationQueue.enqueue(newLearner);

    cout << "\n  [SUCCESS] " << newLearner.name
         << " (ID: " << newLearner.learnerID << ") has been registered.\n"
         << "  Position in queue   : " << registrationQueue.size() << "\n"
         << endl;
}


// ═══════════════════════════════════════════════════════════
//  2. admitNextLearner()
//  Dequeues the front learner from the registration queue
//  and enqueues them into the session queue (if capacity
//  allows).
//
//  DATA STRUCTURE: LearnerQueue (dequeue O(n) shift) →
//                  SessionQueue (enqueue O(1))
//
//  The O(n) shift on dequeue is acceptable; the alternative
//  (circular queue front/rear pointers) adds complexity
//  without benefit at the prototype scale.
// ═══════════════════════════════════════════════════════════
void LearnerManager::admitNextLearner() {
    if (registrationQueue.isEmpty()) {
        cout << "\n  [INFO] No learners are currently waiting to be admitted.\n" << endl;
        return;
    }

    if (sessionQueue.isFull()) {
        Learner nextWaiting;
        registrationQueue.peek(nextWaiting);
        cout << "\n  [INFO] Session is FULL (capacity: "
             << SessionQueue::MAX_SESSION << " learners).\n"
             << "         " << nextWaiting.name
             << " must wait until a seat is freed.\n" << endl;
        return;
    }

    Learner admitted;
    registrationQueue.dequeue(admitted);  // O(n) — shift all elements left
    sessionQueue.enqueue(admitted);       // O(1) — append to session rear

    cout << "\n  ── Learner Admitted ─────────────────────────" << endl;
    cout << "  ┌──────────────────────────────────────────┐" << endl;
    cout << "  │  Learner ID : " << admitted.learnerID                         << endl;
    cout << "  │  Name       : " << admitted.name                              << endl;
    cout << "  │  Student ID : " << admitted.studentID                         << endl;
    cout << "  │  Email      : " << admitted.email                             << endl;
    cout << "  │  Programme  : " << admitted.programme                         << endl;
    cout << "  └──────────────────────────────────────────┘" << endl;
    cout << "  Session occupancy   : " << sessionQueue.size()
         << " / " << SessionQueue::MAX_SESSION << endl;
    cout << "  Learners still waiting : " << registrationQueue.size() << "\n" << endl;
}


// ═══════════════════════════════════════════════════════════
//  3. learnerExitsSession()
//  Dequeues the front learner from the active session,
//  simulating a voluntary exit. Frees up one seat.
//
//  DATA STRUCTURE: SessionQueue (dequeue O(n) shift)
//
//  FIFO exit means the learner who entered the session
//  first is taken as the one exiting — this keeps the
//  model simple and consistent. In a real system you might
//  allow targeting a specific learner; for the prototype
//  FIFO exit is the correct and expected approach.
// ═══════════════════════════════════════════════════════════
void LearnerManager::learnerExitsSession() {
    if (sessionQueue.isEmpty()) {
        cout << "\n  [INFO] The session is currently empty. No one to remove.\n" << endl;
        return;
    }

    Learner exited;
    sessionQueue.dequeue(exited);  // O(n) — front learner exits, rest shift left

    cout << "\n  ── Learner Has Exited the Session ───────────" << endl;
    cout << "  " << exited.name << " (ID: " << exited.learnerID
         << ", " << exited.studentID << ") has left the session." << endl;
    cout << "  Session occupancy   : " << sessionQueue.size()
         << " / " << SessionQueue::MAX_SESSION << endl;
    cout << "  Learners still waiting : " << registrationQueue.size() << "\n" << endl;
}


// ═══════════════════════════════════════════════════════════
//  4. displayRegistrationList()
//  Iterates over the registration queue array from front
//  to back and prints all waiting learners. — O(n)
// ═══════════════════════════════════════════════════════════
void LearnerManager::displayRegistrationList() const {
    cout << "\n  ╔══════════════════════════════════════════════╗" << endl;
    cout << "  ║         REGISTRATION LIST (Waiting)          ║" << endl;
    cout << "  ╚══════════════════════════════════════════════╝" << endl;

    if (registrationQueue.isEmpty()) {
        cout << "  [INFO] No learners currently in the registration queue.\n" << endl;
        return;
    }

    cout << "  Total waiting: " << registrationQueue.size() << " learner(s)\n" << endl;
    printTableHeader();

    const Learner* arr = registrationQueue.getData();
    int            n   = registrationQueue.size();
    for (int i = 0; i < n; i++) {
        printLearnerRow(i + 1, arr[i]);
    }
    cout << endl;
}


// ═══════════════════════════════════════════════════════════
//  5. displaySessionList()
//  Iterates over the session queue array from front to
//  back and prints all active learners. — O(n)
// ═══════════════════════════════════════════════════════════
void LearnerManager::displaySessionList() const {
    cout << "\n  ╔══════════════════════════════════════════════╗" << endl;
    cout << "  ║         ACTIVE SESSION LIST                  ║" << endl;
    cout << "  ╚══════════════════════════════════════════════╝" << endl;

    if (sessionQueue.isEmpty()) {
        cout << "  [INFO] No learners are currently in the active session.\n" << endl;
        return;
    }

    cout << "  Occupancy: " << sessionQueue.size()
         << " / " << SessionQueue::MAX_SESSION << " seats\n" << endl;
    printTableHeader();

    const Learner* arr = sessionQueue.getData();
    int            n   = sessionQueue.size();
    for (int i = 0; i < n; i++) {
        printLearnerRow(i + 1, arr[i]);
    }
    cout << endl;
}


// ═══════════════════════════════════════════════════════════
//  6. showMenu()
//  Text-based console menu. Loops until the user selects
//  option 6 (Exit). All input is validated to prevent
//  crashes on non-numeric input.
// ═══════════════════════════════════════════════════════════
void LearnerManager::showMenu() {
    int choice = 0;

    cout << "\n  ╔══════════════════════════════════════════════╗" << endl;
    cout << "  ║   PLAPS — Task 1: Registration & Sessions    ║" << endl;
    cout << "  ║   Programming Learning Analytics System      ║" << endl;
    cout << "  ╚══════════════════════════════════════════════╝" << endl;

    do {
        // Status summary on every iteration
        cout << "\n  ─────────────────────────────────────────────" << endl;
        cout << "  Waiting (registration queue) : "
             << registrationQueue.size() << endl;
        cout << "  In session                   : "
             << sessionQueue.size() << " / " << SessionQueue::MAX_SESSION << endl;
        cout << "  ─────────────────────────────────────────────" << endl;
        cout << "  [1] Register a New Learner" << endl;
        cout << "  [2] Admit Next Learner into Session" << endl;
        cout << "  [3] Remove Learner from Session (Exit)" << endl;
        cout << "  [4] View Registration List (Waiting Queue)" << endl;
        cout << "  [5] View Active Session List" << endl;
        cout << "  [6] Exit Task 1" << endl;
        cout << "  ─────────────────────────────────────────────" << endl;
        cout << "  Enter your choice: ";

        // Robust input — handles letters/symbols gracefully
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = 0;
        }
        // Consume the trailing newline so getline() works correctly
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                registerLearner();
                break;
            case 2:
                admitNextLearner();
                break;
            case 3:
                learnerExitsSession();
                break;
            case 4:
                displayRegistrationList();
                break;
            case 5:
                displaySessionList();
                break;
            case 6:
                cout << "\n  [INFO] Exiting Task 1. Goodbye!\n" << endl;
                break;
            default:
                cout << "\n  [ERROR] Invalid choice. "
                     << "Please enter a number between 1 and 6.\n" << endl;
                break;
        }

    } while (choice != 6);
}
