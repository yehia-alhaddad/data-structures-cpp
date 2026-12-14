/*
 * ============================================================
 *  Task        : 2 — Activity Navigation & Session Flow
 *  Module      : PLAPS (Programming Learning Analytics &
 *                Personalization System)
 *  Institution : Asia Pacific University
 *  Description : Implementation of ActivityNavigator.
 *                - Custom array-based QUEUE for upcoming
 *                  activities (FIFO ordering guarantees the
 *                  learner works through activities in the
 *                  intended pedagogical sequence).
 *                - Custom array-based STACK for completed
 *                  activities (LIFO ordering lets the learner
 *                  "undo" and revisit the most recently
 *                  finished activity in O(1) time).
 *  Author      : [Your Name]
 *  Date        : 2026-03-15
 * ============================================================
 */

#include "ActivityNavigator.hpp"

#include <iostream>
#include <iomanip>
#include <sstream>

using std::cin;
using std::cout;
using std::endl;
using std::setw;
using std::left;
using std::string;
using std::stringstream;

// ═══════════════════════════════════════════════════════════
//  ActivityQueue Implementation
// ═══════════════════════════════════════════════════════════

ActivityQueue::ActivityQueue() : count(0) {}

// Adds an activity to the REAR of the queue — O(1)
bool ActivityQueue::enqueue(const Activity& act) {
    if (isFull()) return false;
    data[count] = act;
    count++;
    return true;
}

// Removes the activity at the FRONT of the queue — O(n)
// After removal, all remaining elements shift one position
// to the left so the front is always at index 0.
bool ActivityQueue::dequeue(Activity& out) {
    if (isEmpty()) return false;
    out = data[0];                      // Capture front element
    for (int i = 0; i < count - 1; i++) {
        data[i] = data[i + 1];          // Shift left
    }
    count--;
    return true;
}

// Re-inserts an activity at the FRONT of the queue — O(n)
// Used by goBack() to push a retried activity ahead of
// all other upcoming activities.
bool ActivityQueue::enqueueFront(const Activity& act) {
    if (isFull()) return false;
    // Shift all elements one position to the right
    for (int i = count; i > 0; i--) {
        data[i] = data[i - 1];
    }
    data[0] = act;                      // Place at front
    count++;
    return true;
}

// Returns the front element without removing it — O(1)
bool ActivityQueue::peek(Activity& out) const {
    if (isEmpty()) return false;
    out = data[0];
    return true;
}

bool ActivityQueue::isEmpty() const { return count == 0; }
bool ActivityQueue::isFull()  const { return count >= MAX_SIZE; }
int  ActivityQueue::size()    const { return count; }


// ═══════════════════════════════════════════════════════════
//  ActivityStack Implementation
// ═══════════════════════════════════════════════════════════

ActivityStack::ActivityStack() : top(-1) {}

// Pushes an activity onto the TOP of the stack — O(1)
bool ActivityStack::push(const Activity& act) {
    if (isFull()) return false;
    top++;
    data[top] = act;
    return true;
}

// Pops the TOP activity off the stack — O(1)
bool ActivityStack::pop(Activity& out) {
    if (isEmpty()) return false;
    out = data[top];
    top--;
    return true;
}

// Returns the top element without removing it — O(1)
bool ActivityStack::peek(Activity& out) const {
    if (isEmpty()) return false;
    out = data[top];
    return true;
}

bool ActivityStack::isEmpty() const { return top < 0; }
bool ActivityStack::isFull()  const { return top >= MAX_SIZE - 1; }
int  ActivityStack::size()    const { return top + 1; }

const Activity* ActivityStack::getData() const { return data; }


// ═══════════════════════════════════════════════════════════
//  ActivityNavigator — Private Helpers
// ═══════════════════════════════════════════════════════════

// Derives a Pass/Fail string from a numeric score.
string ActivityNavigator::getResult(int score) {
    return (score >= 50) ? "Pass" : "Fail";
}

// Pretty-prints a single Activity to the console.
// showScore = true  →  also displays score + result (for history view)
// showScore = false →  hides score (for upcoming activity preview)
void ActivityNavigator::printActivity(const Activity& act, bool showScore) {
    cout << "  ┌─────────────────────────────────────────┐" << endl;
    cout << "  │  Activity ID : " << act.activityID                           << endl;
    cout << "  │  Topic       : " << act.topic                                 << endl;
    cout << "  │  Difficulty  : " << act.difficulty                            << endl;
    cout << "  │  Question    : " << act.question                              << endl;
    if (showScore) {
        cout << "  │  Score       : " << act.score                             << " / 100" << endl;
        cout << "  │  Result      : " << getResult(act.score)                  << endl;
        cout << "  │  Status      : " << (act.completed ? "Completed" : "Pending") << endl;
    }
    cout << "  └─────────────────────────────────────────┘" << endl;
}


// ═══════════════════════════════════════════════════════════
//  ActivityNavigator — Constructor
// ═══════════════════════════════════════════════════════════

ActivityNavigator::ActivityNavigator() : nextID(1) {}


// ═══════════════════════════════════════════════════════════
//  1. loadActivities()
//  Hardcodes at least 5 activities into the upcoming queue.
//  Covers a variety of C++ topics and difficulty levels.
// ═══════════════════════════════════════════════════════════
void ActivityNavigator::loadActivities() {
    // Each activity is built inline and enqueued.
    // FIFO ensures learners encounter easier material first,
    // progressing naturally to harder concepts.

    Activity a1;
    a1.activityID = nextID++;
    a1.topic      = "Loops";
    a1.question   = "Write a for-loop that prints the numbers 1 to 10.";
    a1.difficulty = "Easy";
    a1.score      = 0;
    a1.completed  = false;
    upcomingQueue.enqueue(a1);

    Activity a2;
    a2.activityID = nextID++;
    a2.topic      = "Arrays";
    a2.question   = "Declare an integer array of size 5, fill it with user input, "
                    "and print the sum.";
    a2.difficulty = "Easy";
    a2.score      = 0;
    a2.completed  = false;
    upcomingQueue.enqueue(a2);

    Activity a3;
    a3.activityID = nextID++;
    a3.topic      = "Functions";
    a3.question   = "Write a function that takes two integers and returns their "
                    "greatest common divisor (GCD).";
    a3.difficulty = "Medium";
    a3.score      = 0;
    a3.completed  = false;
    upcomingQueue.enqueue(a3);

    Activity a4;
    a4.activityID = nextID++;
    a4.topic      = "Recursion";
    a4.question   = "Implement a recursive function to compute the nth Fibonacci "
                    "number.";
    a4.difficulty = "Medium";
    a4.score      = 0;
    a4.completed  = false;
    upcomingQueue.enqueue(a4);

    Activity a5;
    a5.activityID = nextID++;
    a5.topic      = "Pointers";
    a5.question   = "Using pointer arithmetic, reverse an integer array in-place "
                    "without allocating extra memory.";
    a5.difficulty = "Hard";
    a5.score      = 0;
    a5.completed  = false;
    upcomingQueue.enqueue(a5);

    Activity a6;
    a6.activityID = nextID++;
    a6.topic      = "Strings";
    a6.question   = "Write a function that checks whether a given C-string is a "
                    "palindrome using pointer traversal only.";
    a6.difficulty = "Hard";
    a6.score      = 0;
    a6.completed  = false;
    upcomingQueue.enqueue(a6);

    cout << "\n  [INFO] " << upcomingQueue.size()
         << " activities loaded successfully into the session queue.\n" << endl;
}


// ═══════════════════════════════════════════════════════════
//  2. moveForward()
//  Dequeues the next activity, lets the learner enter their
//  score, marks it completed, pushes it to the history stack,
//  and logs the result via Task 3's ActivityLogger.
// ═══════════════════════════════════════════════════════════
void ActivityNavigator::moveForward(string learnerID, ActivityLogger& logger) {
    if (upcomingQueue.isEmpty()) {
        cout << "\n  [INFO] All activities have been completed for this session!\n"
             << "         There are no more activities in the queue.\n" << endl;
        return;
    }

    Activity current;
    upcomingQueue.dequeue(current);    // Remove from front (FIFO) — O(n) shift

    cout << "\n  ── Attempting Activity ──────────────────────" << endl;
    printActivity(current);

    // Prompt learner for their score
    int inputScore = -1;
    while (inputScore < 0 || inputScore > 100) {
        cout << "  Enter your score for this activity (0 - 100): ";
        if (!(cin >> inputScore)) {
            // Clear bad input
            cin.clear();
            cin.ignore(1000, '\n');
            inputScore = -1;
            cout << "  [ERROR] Invalid input. Please enter a number between 0 and 100.\n";
        } else if (inputScore < 0 || inputScore > 100) {
            cout << "  [ERROR] Score must be between 0 and 100.\n";
        }
    }
    cin.ignore(1000, '\n');

    // Update activity record
    current.score     = inputScore;
    current.completed = true;

    string result = getResult(current.score);

    cout << "\n  ── Result ───────────────────────────────────" << endl;
    cout << "  Score : " << current.score << " / 100" << endl;
    cout << "  Result: " << result          << endl;

    // Push to history stack — O(1) LIFO push
    historyStack.push(current);

    // ─── Task 3 Integration ───
    // Forward the completed activity record to the ActivityLogger
    // so that Task 3's analytics module can persist it.
    logger.logActivity(learnerID,
                       current.topic,
                       current.score,
                       current.difficulty,
                       result);

    cout << "\n  [INFO] Activity logged and saved to history.\n" << endl;
}


// ═══════════════════════════════════════════════════════════
//  3. goBack()
//  Pops the most recent activity off the history stack and
//  re-inserts it at the FRONT of the queue so the learner
//  can retry it immediately — O(1) pop + O(n) front-insert.
// ═══════════════════════════════════════════════════════════
void ActivityNavigator::goBack() {
    if (historyStack.isEmpty()) {
        cout << "\n  [INFO] Nothing to go back to. "
             << "You have not completed any activities yet.\n" << endl;
        return;
    }

    Activity previous;
    historyStack.pop(previous);        // O(1) — LIFO pop from stack top

    // Reset the activity so it can be reattempted cleanly
    previous.score     = 0;
    previous.completed = false;

    // Place it at the very front of the upcoming queue — O(n) shift
    upcomingQueue.enqueueFront(previous);

    cout << "\n  ── Activity Sent Back ───────────────────────" << endl;
    cout << "  Activity #" << previous.activityID
         << " [" << previous.topic << "] has been moved back to the"
         << "\n  front of the queue for reattempt." << endl;
    cout << endl;
}


// ═══════════════════════════════════════════════════════════
//  4. viewCurrentActivity()
//  Peeks at the front of the queue without removing it — O(1).
// ═══════════════════════════════════════════════════════════
void ActivityNavigator::viewCurrentActivity() const {
    if (upcomingQueue.isEmpty()) {
        cout << "\n  [INFO] The activity queue is empty. "
             << "No upcoming activities to display.\n" << endl;
        return;
    }

    Activity front;
    upcomingQueue.peek(front);         // Non-destructive front read — O(1)

    cout << "\n  ── Next Upcoming Activity ───────────────────" << endl;
    printActivity(front, false);
    cout << "  [" << upcomingQueue.size() - 1
         << " more activity/activities after this one]\n" << endl;
}


// ═══════════════════════════════════════════════════════════
//  5. viewHistory()
//  Iterates through the history stack from top to bottom
//  and displays every completed activity.
//  (Iteration is O(n); individual access is O(1).)
// ═══════════════════════════════════════════════════════════
void ActivityNavigator::viewHistory() const {
    if (historyStack.isEmpty()) {
        cout << "\n  [INFO] History is empty. "
             << "Complete at least one activity to see it here.\n" << endl;
        return;
    }

    cout << "\n  ── Completed Activity History ───────────────" << endl;
    cout << "  (Most recent first — top of the stack)\n" << endl;

    // Access the internal array directly (read-only pointer)
    // Iterate from top downward to show newest first
    const Activity* arr  = historyStack.getData();
    int             topI = historyStack.size() - 1;

    cout << "  "
         << left << setw(5)  << "No."
         << left << setw(6)  << "ID"
         << left << setw(14) << "Topic"
         << left << setw(10) << "Difficulty"
         << left << setw(8)  << "Score"
         << left << setw(8)  << "Result"
         << endl;
    cout << "  " << string(52, '-') << endl;

    for (int i = topI; i >= 0; i--) {
        const Activity& a = arr[i];
        cout << "  "
             << left << setw(5)  << (topI - i + 1)
             << left << setw(6)  << a.activityID
             << left << setw(14) << a.topic
             << left << setw(10) << a.difficulty
             << left << setw(8)  << a.score
             << left << setw(8)  << getResult(a.score)
             << endl;
    }
    cout << endl;
}


// ═══════════════════════════════════════════════════════════
//  6. showMenu()
//  Text-based console menu. Loops until the learner selects
//  "Return to Main Menu" (option 5).
// ═══════════════════════════════════════════════════════════
void ActivityNavigator::showMenu(string learnerID, ActivityLogger& logger) {
    int choice = 0;

    cout << "\n  ╔══════════════════════════════════════════╗" << endl;
    cout << "  ║   PLAPS — Activity Navigator             ║" << endl;
    cout << "  ║   Learner ID : " << learnerID
         << string(26 - (int)learnerID.size(), ' ') << "║" << endl;
    cout << "  ╚══════════════════════════════════════════╝" << endl;

    do {
        cout << "\n  ─────────────────────────────────────────" << endl;
        cout << "  [1] View Next Activity" << endl;
        cout << "  [2] Attempt Next Activity (Move Forward)" << endl;
        cout << "  [3] Go Back to Previous Activity" << endl;
        cout << "  [4] View Completed Activity History" << endl;
        cout << "  [5] Return to Main Menu" << endl;
        cout << "  ─────────────────────────────────────────" << endl;

        // Remaining in queue / history summary line
        cout << "  Queue: " << upcomingQueue.size()
             << " remaining  |  History: " << historyStack.size()
             << " completed" << endl;

        cout << "\n  Enter your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }
        cin.ignore(1000, '\n');

        switch (choice) {
            case 1:
                viewCurrentActivity();
                break;
            case 2:
                moveForward(learnerID, logger);
                break;
            case 3:
                goBack();
                break;
            case 4:
                viewHistory();
                break;
            case 5:
                cout << "\n  [INFO] Returning to Main Menu...\n" << endl;
                break;
            default:
                cout << "\n  [ERROR] Invalid choice. "
                     << "Please enter a number between 1 and 5.\n" << endl;
                break;
        }

    } while (choice != 5);
}
