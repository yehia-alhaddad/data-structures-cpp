#include "ActivityLogger.hpp"
#include <cstring>

ActivityLogger::ActivityLogger(CircularActivityLog& log) : circLog(log), nextID(1) {}

// Converts Task 2's string parameters into an ActivityRecord and
// forwards it to the shared circular queue (Task 3 integration).
void ActivityLogger::logActivity(string learnerID, string topic,
                                  int score, string difficulty, string result) {
    ActivityRecord rec;
    rec.activityID = nextID++;
    rec.score      = score;

    strncpy(rec.learnerName, learnerID.c_str(),  49); rec.learnerName[49] = '\0';
    strncpy(rec.topic,       topic.c_str(),       49); rec.topic[49]       = '\0';
    strncpy(rec.difficulty,  difficulty.c_str(),  19); rec.difficulty[19]  = '\0';
    strncpy(rec.result,      result.c_str(),       9); rec.result[9]        = '\0';

    circLog.addLog(rec);
}
